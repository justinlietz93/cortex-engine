#!/usr/bin/env python3
from __future__ import annotations

import hashlib
import json
from dataclasses import dataclass

from oi1_reference import Lifted, canonical
from oi4_cortex_port_reference import Binding, Observation, ReadPort


class AdmissionFailure(ValueError):
    pass


@dataclass(frozen=True)
class PolicyDescriptor:
    policy_id: int
    version: int
    queries: tuple[tuple, ...]
    max_intents: int


@dataclass(frozen=True)
class Cause:
    cause_id: int
    kind: str
    source_scope: int
    source_sequence: int
    payload_fingerprint: str


@dataclass(frozen=True)
class ParticipantVersion:
    participant_id: int
    version: int


@dataclass(frozen=True)
class AdmissionRequest:
    policy_id: int
    policy_version: int
    cause: Cause
    orthad_binding: Binding
    participants: tuple[ParticipantVersion, ...]


@dataclass(frozen=True)
class PolicyInput:
    cause: Cause
    observations: tuple[Observation, ...]


@dataclass(frozen=True)
class TestIntent:
    participant_id: int
    value: int


@dataclass(frozen=True)
class AdmissionReceipt:
    policy_id: int
    policy_version: int
    cause_id: int
    orthad_binding: Binding
    participant_count: int
    intent_count: int
    world_version: int
    world_value: int


class CountingPort:
    def __init__(self, state: Lifted, version: int):
        self._port = ReadPort(state, version)
        self.observations = 0

    @property
    def binding(self) -> Binding:
        return self._port.binding

    def observe(self, query: tuple) -> Observation:
        self.observations += 1
        return self._port.observe(query)


class Workspace:
    def __init__(self, observation_capacity: int, intent_capacity: int):
        self.observation_capacity = observation_capacity
        self.intent_capacity = intent_capacity
        self.observations: list[Observation] = []
        self.intents: list[TestIntent] = []

    def clear(self) -> None:
        self.observations.clear()
        self.intents.clear()

    def is_clear(self) -> bool:
        return not self.observations and not self.intents


class TestPolicy:
    def __init__(
        self,
        descriptor: PolicyDescriptor,
        *,
        fail: bool = False,
        extra_intent: bool = False,
    ):
        self.descriptor = descriptor
        self.fail = fail
        self.extra_intent = extra_intent

    def map(self, policy_input: PolicyInput) -> list[TestIntent]:
        if self.fail:
            raise AdmissionFailure("policy invariant")
        if tuple(item.query for item in policy_input.observations) != self.descriptor.queries:
            raise AdmissionFailure("observation declaration mismatch")
        completed, active = policy_input.observations[0].value
        intents = [TestIntent(17, completed * 100 + active)]
        if self.extra_intent:
            intents.append(TestIntent(17, 0))
        return intents


class TestWorld:
    def __init__(self, *, reject: bool = False):
        self.version = 0
        self.value = 0
        self.reject = reject

    def snapshot(self) -> tuple[int, int]:
        return self.version, self.value

    def stage(
        self,
        cause: Cause,
        participants: tuple[ParticipantVersion, ...],
        intents: tuple[TestIntent, ...],
    ) -> tuple[int, int]:
        if self.reject:
            raise AdmissionFailure("world invariant")
        if cause.cause_id <= 0 or participants != (ParticipantVersion(17, self.version),):
            raise AdmissionFailure("world guard")
        if len(intents) != 1 or intents[0].participant_id != 17:
            raise AdmissionFailure("world intent")
        return self.version + 1, intents[0].value

    def publish(self, candidate: tuple[int, int]) -> None:
        self.version, self.value = candidate


def validate_descriptor(descriptor: PolicyDescriptor) -> None:
    if descriptor.policy_id <= 0 or descriptor.version <= 0:
        raise AdmissionFailure("invalid policy identity")
    if not descriptor.queries:
        raise AdmissionFailure("missing query declaration")
    if len(set(descriptor.queries)) != len(descriptor.queries):
        raise AdmissionFailure("duplicate query declaration")
    if descriptor.max_intents <= 0:
        raise AdmissionFailure("invalid intent limit")


def admit(
    port: CountingPort,
    request: AdmissionRequest,
    registry: dict[int, TestPolicy],
    registered_causes: set[Cause],
    world: TestWorld,
    workspace: Workspace,
) -> AdmissionReceipt:
    workspace.clear()
    try:
        if request.policy_id <= 0 or request.policy_version <= 0:
            raise AdmissionFailure("invalid policy request")
        policy = registry.get(request.policy_id)
        if policy is None:
            raise AdmissionFailure("unknown policy")
        descriptor = policy.descriptor
        validate_descriptor(descriptor)
        if descriptor.policy_id != request.policy_id:
            raise AdmissionFailure("policy identity mismatch")
        if descriptor.version != request.policy_version:
            raise AdmissionFailure("policy version mismatch")
        if request.cause.cause_id <= 0:
            raise AdmissionFailure("invalid cause")
        if request.cause not in registered_causes:
            raise AdmissionFailure("unregistered cause")
        if request.orthad_binding.state_version != port.binding.state_version:
            raise AdmissionFailure("stale Orthad version")
        if request.orthad_binding.state_fingerprint != port.binding.state_fingerprint:
            raise AdmissionFailure("stale Orthad fingerprint")
        if not request.participants:
            raise AdmissionFailure("participants missing")
        participant_ids = tuple(item.participant_id for item in request.participants)
        if any(item <= 0 for item in participant_ids):
            raise AdmissionFailure("invalid participant")
        if participant_ids != tuple(sorted(set(participant_ids))):
            raise AdmissionFailure("participants not canonical")
        if workspace.observation_capacity < len(descriptor.queries):
            raise AdmissionFailure("observation capacity")
        if workspace.intent_capacity < descriptor.max_intents:
            raise AdmissionFailure("intent capacity")

        for query in descriptor.queries:
            observation = port.observe(query)
            if observation.binding != request.orthad_binding or observation.query != query:
                raise AdmissionFailure("substituted observation")
            workspace.observations.append(observation)

        mapped = policy.map(PolicyInput(request.cause, tuple(workspace.observations)))
        if len(mapped) > descriptor.max_intents:
            raise AdmissionFailure("intent limit")
        workspace.intents.extend(mapped)
        candidate = world.stage(
            request.cause,
            request.participants,
            tuple(workspace.intents),
        )
        world.publish(candidate)
        return AdmissionReceipt(
            request.policy_id,
            request.policy_version,
            request.cause.cause_id,
            request.orthad_binding,
            len(request.participants),
            len(workspace.intents),
            world.version,
            world.value,
        )
    finally:
        workspace.clear()


def expect_failure(action) -> bool:
    try:
        action()
    except (AdmissionFailure, AttributeError, TypeError):
        return True
    return False


def main() -> None:
    state = Lifted.initial()
    states: dict[int, Lifted] = {}
    wanted = {0, 15, 45, 103}
    for tick in range(104):
        if tick in wanted:
            states[tick] = state
        state = state.tick()

    descriptor = PolicyDescriptor(23, 1, (("layer_summary",),), 1)
    policy = TestPolicy(descriptor)
    test_registry = {descriptor.policy_id: policy}
    production_registry: dict[int, TestPolicy] = {}
    cause = Cause(29, "external_input", 7, 3, "c5" * 32)
    participants = (ParticipantVersion(17, 0),)
    port = CountingPort(states[45], 45)
    request = AdmissionRequest(23, 1, cause, port.binding, participants)

    def failure_case(
        changed_request: AdmissionRequest = request,
        *,
        registry: dict[int, TestPolicy] = test_registry,
        causes: set[Cause] | None = None,
        world: TestWorld | None = None,
        workspace: Workspace | None = None,
        expected_queries: int = 0,
    ) -> bool:
        test_world = world or TestWorld()
        before = test_world.snapshot()
        test_workspace = workspace or Workspace(1, 1)
        before_observations = port.observations
        failed = expect_failure(
            lambda: admit(
                port,
                changed_request,
                registry,
                {cause} if causes is None else causes,
                test_world,
                test_workspace,
            )
        )
        return (
            failed
            and test_world.snapshot() == before
            and test_workspace.is_clear()
            and port.observations - before_observations == expected_queries
        )

    stale_version = AdmissionRequest(23, 1, cause, Binding(44, port.binding.state_fingerprint), participants)
    stale_fingerprint = AdmissionRequest(23, 1, cause, Binding(45, "46" * 32), participants)
    missing_participants = AdmissionRequest(23, 1, cause, port.binding, ())
    noncanonical = AdmissionRequest(
        23,
        1,
        cause,
        port.binding,
        (ParticipantVersion(17, 0), ParticipantVersion(17, 1)),
    )
    wrong_policy_version = AdmissionRequest(23, 2, cause, port.binding, participants)
    duplicate_policy = TestPolicy(PolicyDescriptor(23, 1, (("layer_summary",), ("layer_summary",)), 1))

    baseline_bytes = canonical(states[45])
    success_world = TestWorld()
    success_workspace = Workspace(1, 1)
    success_receipt = admit(
        port,
        request,
        test_registry,
        {cause},
        success_world,
        success_workspace,
    )

    replay_records: list[list] = []
    replay_equal = True
    for tick in sorted(states):
        replay_cause = Cause(
            1000 + tick,
            "external_input",
            7,
            tick,
            hashlib.sha256(f"oi5:{tick}".encode()).hexdigest(),
        )
        left_port = CountingPort(states[tick], tick)
        right_port = CountingPort(states[tick], tick)
        replay_request_left = AdmissionRequest(23, 1, replay_cause, left_port.binding, participants)
        replay_request_right = AdmissionRequest(23, 1, replay_cause, right_port.binding, participants)
        left_world = TestWorld()
        right_world = TestWorld()
        left = admit(left_port, replay_request_left, test_registry, {replay_cause}, left_world, Workspace(1, 1))
        right = admit(right_port, replay_request_right, test_registry, {replay_cause}, right_world, Workspace(1, 1))
        replay_equal &= left == right and left_world.snapshot() == right_world.snapshot()
        replay_records.append(
            [
                tick,
                left.orthad_binding.state_fingerprint,
                left.cause_id,
                left.participant_count,
                left.intent_count,
                left.world_version,
                left.world_value,
            ]
        )

    checks = {
        "production_registry_is_empty": not production_registry,
        "unknown_policy_rejects_without_query": failure_case(registry=production_registry),
        "policy_version_mismatch_rejects": failure_case(wrong_policy_version),
        "duplicate_query_declaration_rejects": failure_case(registry={23: duplicate_policy}),
        "unregistered_cause_rejects": failure_case(causes=set()),
        "stale_orthad_version_rejects": failure_case(stale_version),
        "stale_orthad_fingerprint_rejects": failure_case(stale_fingerprint),
        "missing_participants_rejects": failure_case(missing_participants),
        "noncanonical_participants_reject": failure_case(noncanonical),
        "observation_capacity_rejects": failure_case(workspace=Workspace(0, 1)),
        "intent_capacity_rejects": failure_case(workspace=Workspace(1, 0)),
        "policy_failure_rolls_back": failure_case(
            registry={23: TestPolicy(descriptor, fail=True)}, expected_queries=1
        ),
        "intent_limit_rolls_back": failure_case(
            registry={23: TestPolicy(descriptor, extra_intent=True)}, expected_queries=1
        ),
        "world_stage_failure_rolls_back": failure_case(
            world=TestWorld(reject=True), expected_queries=1
        ),
        "successful_test_policy_is_exact": (
            success_receipt.orthad_binding == port.binding
            and success_world.snapshot() == (1, 202)
            and success_workspace.is_clear()
            and canonical(states[45]) == baseline_bytes
        ),
        "admission_has_no_tick_or_primitive_input": (
            not hasattr(request, "tick")
            and not hasattr(request, "primitive")
            and not hasattr(PolicyInput, "observe")
        ),
        "synthetic_replay_is_deterministic": replay_equal,
    }

    failed = [name for name, passed in checks.items() if not passed]
    encoded = json.dumps(replay_records, separators=(",", ":"), sort_keys=False).encode()
    report = {
        "baseline": "ADR-0020 over accepted OI-4",
        "checks_passed": len(checks) - len(failed),
        "checks_total": len(checks),
        "computed_verdict": "PASS" if not failed else "FAIL",
        "failed_checks": failed,
        "normalized_test_admissions": len(replay_records),
        "normalized_test_admission_sha256": hashlib.sha256(encoded).hexdigest(),
        "production_policy_count": len(production_registry),
        "synthetic_policy_scope": "offline-validation-only",
    }
    print(json.dumps(report, indent=2, sort_keys=True))
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
