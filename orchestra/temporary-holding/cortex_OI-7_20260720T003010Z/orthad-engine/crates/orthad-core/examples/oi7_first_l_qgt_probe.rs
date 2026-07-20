use std::env;
use std::fs::{self, File};
use std::io::{BufWriter, Write};
use std::path::{Path, PathBuf};

use orthad_arithmetic::{BigInt, BigNat, GaussianRational, Sign};
use orthad_core::{LiftedState, Primitive, TickWorkspace};

#[derive(Clone, Copy, Debug, Default)]
struct Complex64 {
    re: f64,
    im: f64,
}

impl Complex64 {
    fn sub(self, other: Self) -> Self {
        Self {
            re: self.re - other.re,
            im: self.im - other.im,
        }
    }

    fn mul(self, other: Self) -> Self {
        Self {
            re: self.re * other.re - self.im * other.im,
            im: self.re * other.im + self.im * other.re,
        }
    }

    fn scale(self, value: f64) -> Self {
        Self {
            re: self.re * value,
            im: self.im * value,
        }
    }

    fn conj(self) -> Self {
        Self {
            re: self.re,
            im: -self.im,
        }
    }

    fn norm_sq(self) -> f64 {
        self.re * self.re + self.im * self.im
    }

    fn abs(self) -> f64 {
        self.norm_sq().sqrt()
    }

}

#[derive(Clone, Debug)]
struct RelationSample {
    label: String,
    kind: &'static str,
    value: Complex64,
}

#[derive(Clone, Copy, Debug, Default)]
struct TransitionMetric {
    comparable: bool,
    fidelity: f64,
    chordal_distance: f64,
    aligned_residual_ratio: f64,
    cross_fraction: f64,
}

#[derive(Clone, Copy, Debug, Default)]
struct GeometryMetric {
    lambda_max: f64,
    lambda_min: f64,
    rank: u8,
    nonzero_triangles: usize,
    max_abs_doubled_area: f64,
}

fn nat_to_scaled(value: &BigNat) -> Result<(f64, i32), String> {
    let bytes = value.try_to_be_bytes().map_err(|error| format!("{error:?}"))?;
    if bytes.is_empty() {
        return Ok((0.0, 0));
    }
    let take = bytes.len().min(8);
    let mut mantissa = 0_u64;
    for byte in &bytes[..take] {
        mantissa = (mantissa << 8) | u64::from(*byte);
    }
    let omitted = bytes.len() - take;
    let exponent = i32::try_from(omitted)
        .map_err(|_| "natural exponent does not fit i32".to_string())?
        .checked_mul(8)
        .ok_or_else(|| "natural exponent overflow".to_string())?;
    Ok((mantissa as f64, exponent))
}

fn nat_ratio(numerator: &BigNat, denominator: &BigNat) -> Result<f64, String> {
    let (num_mantissa, num_exponent) = nat_to_scaled(numerator)?;
    let (den_mantissa, den_exponent) = nat_to_scaled(denominator)?;
    if den_mantissa == 0.0 {
        return Err("zero denominator".to_string());
    }
    Ok((num_mantissa / den_mantissa) * 2_f64.powi(num_exponent - den_exponent))
}

fn signed_ratio(value: &BigInt, denominator: &BigNat) -> Result<f64, String> {
    let magnitude = nat_ratio(value.magnitude(), denominator)?;
    Ok(match value.sign() {
        Sign::Negative => -magnitude,
        Sign::Zero => 0.0,
        Sign::Positive => magnitude,
    })
}

fn gaussian_to_complex(value: &GaussianRational) -> Result<Complex64, String> {
    Ok(Complex64 {
        re: signed_ratio(value.real(), value.denominator())?,
        im: signed_ratio(value.imaginary(), value.denominator())?,
    })
}

fn relation_field(state: &LiftedState) -> Result<Vec<RelationSample>, String> {
    let hierarchy = state.primary_relation().hierarchy();
    let layer_count = hierarchy.completed_count() + 1;
    let mut layers = Vec::with_capacity(layer_count);
    for layer_index in 0..layer_count {
        let layer = hierarchy
            .layer(layer_index)
            .ok_or_else(|| "missing layer".to_string())?;
        let mut values = Vec::with_capacity(layer.point_count());
        for point_index in 0..layer.point_count() {
            values.push(gaussian_to_complex(
                layer
                    .point(point_index)
                    .ok_or_else(|| "missing point".to_string())?,
            )?);
        }
        layers.push(values);
    }

    let mut output = Vec::new();
    let active_layer = layer_count - 1;
    for (layer_index, layer) in layers.iter().enumerate() {
        let kind = if layer_index == active_layer {
            "within_active"
        } else {
            "within_completed"
        };
        for left in 0..layer.len() {
            for right in left + 1..layer.len() {
                output.push(RelationSample {
                    label: format!("W:{layer_index}:{left}:{right}"),
                    kind,
                    value: layer[right].sub(layer[left]),
                });
            }
        }
    }
    for source_layer in 0..layer_count {
        for target_layer in 0..layer_count {
            if source_layer == target_layer {
                continue;
            }
            for (source_point, source) in layers[source_layer].iter().copied().enumerate() {
                for (target_point, target) in layers[target_layer].iter().copied().enumerate() {
                    output.push(RelationSample {
                        label: format!(
                            "C:{source_layer}:{target_layer}:{source_point}:{target_point}"
                        ),
                        kind: "cross",
                        value: target.sub(source),
                    });
                }
            }
        }
    }
    output.sort_by(|left, right| left.label.cmp(&right.label));
    Ok(output)
}

fn inner(left: &[Complex64], right: &[Complex64]) -> Complex64 {
    left.iter()
        .copied()
        .zip(right.iter().copied())
        .fold(Complex64::default(), |sum, (a, b)| {
            let term = a.conj().mul(b);
            Complex64 {
                re: sum.re + term.re,
                im: sum.im + term.im,
            }
        })
}

fn compare_fields(before: &[RelationSample], after: &[RelationSample]) -> TransitionMetric {
    if before.len() != after.len()
        || before
            .iter()
            .zip(after)
            .any(|(left, right)| left.label != right.label)
    {
        return TransitionMetric::default();
    }
    let left: Vec<_> = before.iter().map(|sample| sample.value).collect();
    let right: Vec<_> = after.iter().map(|sample| sample.value).collect();
    let norm_left: f64 = left.iter().map(|value| value.norm_sq()).sum();
    let norm_right: f64 = right.iter().map(|value| value.norm_sq()).sum();
    let overlap = inner(&left, &right);
    let overlap_abs = overlap.abs();
    let alignment = if overlap_abs == 0.0 {
        Complex64 { re: 1.0, im: 0.0 }
    } else {
        overlap.scale(1.0 / overlap_abs)
    };
    let fidelity = overlap_abs * overlap_abs / (norm_left * norm_right);
    let mut total_residual = 0.0;
    let mut cross_residual = 0.0;
    for ((sample, left_value), right_value) in before.iter().zip(left).zip(right) {
        let residual = right_value.sub(alignment.mul(left_value));
        let energy = residual.norm_sq();
        total_residual += energy;
        if sample.kind == "cross" {
            cross_residual += energy;
        }
    }
    TransitionMetric {
        comparable: true,
        fidelity,
        chordal_distance: (1.0 - fidelity).max(0.0),
        aligned_residual_ratio: total_residual / (norm_left + norm_right),
        cross_fraction: if total_residual == 0.0 {
            0.0
        } else {
            cross_residual / total_residual
        },
    }
}

fn covariance(values: &[Complex64]) -> (f64, f64) {
    let count = values.len() as f64;
    let mean_re = values.iter().map(|value| value.re).sum::<f64>() / count;
    let mean_im = values.iter().map(|value| value.im).sum::<f64>() / count;
    let cxx = values
        .iter()
        .map(|value| (value.re - mean_re).powi(2))
        .sum::<f64>()
        / count;
    let cyy = values
        .iter()
        .map(|value| (value.im - mean_im).powi(2))
        .sum::<f64>()
        / count;
    let cxy = values
        .iter()
        .map(|value| (value.re - mean_re) * (value.im - mean_im))
        .sum::<f64>()
        / count;
    let trace = cxx + cyy;
    let root = ((cxx - cyy).powi(2) + 4.0 * cxy * cxy).max(0.0).sqrt();
    ((trace + root) / 2.0, (trace - root) / 2.0)
}

fn geometry(state: &LiftedState, field: &[RelationSample]) -> Result<GeometryMetric, String> {
    let hierarchy = state.primary_relation().hierarchy();
    let layer_count = hierarchy.completed_count() + 1;
    let mut points = Vec::new();
    for layer_index in 0..layer_count {
        let layer = hierarchy
            .layer(layer_index)
            .ok_or_else(|| "missing layer".to_string())?;
        for point_index in 0..layer.point_count() {
            points.push(gaussian_to_complex(
                layer
                    .point(point_index)
                    .ok_or_else(|| "missing point".to_string())?,
            )?);
        }
    }
    let relation_values: Vec<_> = field.iter().map(|sample| sample.value).collect();
    let (lambda_max, lambda_min) = covariance(&relation_values);
    let rank = if lambda_max <= 1e-28 {
        0
    } else if lambda_min > lambda_max * 1e-12 {
        2
    } else {
        1
    };
    let mut nonzero_triangles = 0_usize;
    let mut max_abs_doubled_area = 0.0_f64;
    for left in 0..points.len() {
        for center in left + 1..points.len() {
            for right in center + 1..points.len() {
                let first = points[center].sub(points[left]);
                let second = points[right].sub(points[left]);
                let area = first.re * second.im - first.im * second.re;
                if area.abs() > 1e-15 {
                    nonzero_triangles += 1;
                    max_abs_doubled_area = max_abs_doubled_area.max(area.abs());
                }
            }
        }
    }
    Ok(GeometryMetric {
        lambda_max,
        lambda_min,
        rank,
        nonzero_triangles,
        max_abs_doubled_area,
    })
}

fn layer_norm_sq(state: &LiftedState, layer_index: usize) -> Result<f64, String> {
    let layer = state
        .primary_relation()
        .hierarchy()
        .layer(layer_index)
        .ok_or_else(|| "missing layer".to_string())?;
    let mut total = 0.0;
    for point_index in 0..layer.point_count() {
        total += gaussian_to_complex(
            layer
                .point(point_index)
                .ok_or_else(|| "missing point".to_string())?,
        )?
        .norm_sq();
    }
    Ok(total)
}

fn active_point_real(state: &LiftedState, point_index: usize) -> Result<f64, String> {
    let value = state
        .primary_relation()
        .hierarchy()
        .active()
        .point(point_index)
        .ok_or_else(|| "missing active point".to_string())?;
    Ok(gaussian_to_complex(value)?.re)
}

fn hex(bytes: &[u8]) -> String {
    let mut text = String::with_capacity(bytes.len() * 2);
    for byte in bytes {
        use std::fmt::Write as _;
        let _ = write!(text, "{byte:02x}");
    }
    text
}

fn parse_args() -> Result<(usize, PathBuf), String> {
    let mut args = env::args().skip(1);
    let ticks = match args.next() {
        Some(value) => value
            .parse::<usize>()
            .map_err(|_| "ticks must be a nonnegative integer".to_string())?,
        None => 103,
    };
    if ticks < 17 {
        return Err("ticks must be at least 17".to_string());
    }
    let output = args
        .next()
        .map(PathBuf::from)
        .unwrap_or_else(|| PathBuf::from("oi7-first-l-results"));
    if args.next().is_some() {
        return Err("usage: oi7_first_l_qgt_probe [ticks] [output-directory]".to_string());
    }
    Ok((ticks, output))
}

fn write_summary(
    path: &Path,
    ticks: usize,
    first_l_index: usize,
    pre_l_geometry: GeometryMetric,
    first_l_geometry: GeometryMetric,
    pre_l_q_max: f64,
    first_post_l_q: TransitionMetric,
    old_norm_sq: f64,
    c: f64,
    fingerprint: &[u8; 32],
) -> Result<(), String> {
    let active_norm_sq = 1.0 + c * c;
    let total_norm_sq = old_norm_sq + active_norm_sq;
    let g_cc = (old_norm_sq + 1.0) / total_norm_sq.powi(2);
    let g_phiphi = active_norm_sq * old_norm_sq / total_norm_sq.powi(2);
    let omega_cphi = -2.0 * c * old_norm_sq / total_norm_sq.powi(2);
    let all_pass = first_l_index == 15
        && pre_l_geometry.rank == 1
        && first_l_geometry.rank == 2
        && first_l_geometry.nonzero_triangles > 0
        && pre_l_q_max < 1e-12
        && first_post_l_q.chordal_distance > 1e-6
        && first_post_l_q.cross_fraction > 0.5
        && g_cc > 0.0
        && g_phiphi > 0.0
        && omega_cphi.abs() > 1e-12;
    let file = File::create(path).map_err(|error| error.to_string())?;
    let mut writer = BufWriter::new(file);
    writeln!(writer, "{{").map_err(|error| error.to_string())?;
    writeln!(writer, "  \"probe\": \"actual Orthad engine first-L relation/QGT probe\",")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"causal_index_is_not_physical_time\": true,")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"ticks_executed\": {ticks},")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"first_l_causal_index\": {first_l_index},")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"pre_l_relation_lambda_max\": {:.17},", pre_l_geometry.lambda_max)
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"pre_l_relation_lambda_min\": {:.17},", pre_l_geometry.lambda_min)
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"pre_l_relation_rank\": {},", pre_l_geometry.rank)
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"first_l_relation_lambda_max\": {:.17},", first_l_geometry.lambda_max)
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"first_l_relation_lambda_min\": {:.17},", first_l_geometry.lambda_min)
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"first_l_relation_rank\": {},", first_l_geometry.rank)
        .map_err(|error| error.to_string())?;
    writeln!(
        writer,
        "  \"first_l_nonzero_triangle_count\": {},",
        first_l_geometry.nonzero_triangles
    )
    .map_err(|error| error.to_string())?;
    writeln!(
        writer,
        "  \"first_l_max_abs_doubled_area\": {:.17},",
        first_l_geometry.max_abs_doubled_area
    )
    .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"pre_l_q_max_chordal_distance\": {pre_l_q_max:.17},")
        .map_err(|error| error.to_string())?;
    writeln!(
        writer,
        "  \"first_post_l_q_fidelity\": {:.17},",
        first_post_l_q.fidelity
    )
    .map_err(|error| error.to_string())?;
    writeln!(
        writer,
        "  \"first_post_l_q_chordal_distance\": {:.17},",
        first_post_l_q.chordal_distance
    )
    .map_err(|error| error.to_string())?;
    writeln!(
        writer,
        "  \"first_post_l_q_aligned_residual_ratio\": {:.17},",
        first_post_l_q.aligned_residual_ratio
    )
    .map_err(|error| error.to_string())?;
    writeln!(
        writer,
        "  \"first_post_l_q_cross_fraction\": {:.17},",
        first_post_l_q.cross_fraction
    )
    .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"old_layer_norm_sq\": {old_norm_sq:.17},")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"post_l_b_c\": {c:.17},")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"g_cc\": {g_cc:.17},")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"g_phiphi\": {g_phiphi:.17},")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"omega_cphi\": {omega_cphi:.17},")
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"final_fingerprint\": \"{}\",", hex(fingerprint))
        .map_err(|error| error.to_string())?;
    writeln!(writer, "  \"all_gates_pass\": {all_pass}").map_err(|error| error.to_string())?;
    writeln!(writer, "}}").map_err(|error| error.to_string())?;
    writer.flush().map_err(|error| error.to_string())?;
    if all_pass {
        Ok(())
    } else {
        Err("one or more first-L probe gates failed".to_string())
    }
}

fn run() -> Result<(), String> {
    let (ticks, output) = parse_args()?;
    fs::create_dir_all(&output).map_err(|error| error.to_string())?;
    let csv = File::create(output.join("rust_transition_metrics.csv"))
        .map_err(|error| error.to_string())?;
    let mut csv = BufWriter::new(csv);
    writeln!(
        csv,
        "from_causal_index,to_causal_index,primitive,domain_before,domain_after,comparable,fidelity,chordal_distance,aligned_residual_ratio,cross_fraction"
    )
    .map_err(|error| error.to_string())?;

    let mut state = LiftedState::initial().map_err(|error| format!("{error:?}"))?;
    let mut workspace = TickWorkspace::unbounded();
    let mut previous_field = relation_field(&state)?;
    let mut first_l_index = None;
    let mut pre_l_geometry = GeometryMetric::default();
    let mut first_l_geometry = GeometryMetric::default();
    let mut pre_l_q_max = 0.0_f64;
    let mut first_post_l_q = TransitionMetric::default();
    let mut old_norm_sq = 0.0_f64;
    let mut post_l_b_c = 0.0_f64;

    for causal_index in 1..=ticks {
        let domain_before = state.xi().a().try_to_usize().map_err(|error| format!("{error:?}"))?;
        let outcome = state.tick(&mut workspace).map_err(|error| format!("{error:?}"))?;
        let primitive = outcome.receipt().primitive();
        let next = outcome.into_parts().0;
        let domain_after = next.xi().a().try_to_usize().map_err(|error| format!("{error:?}"))?;
        let current_field = relation_field(&next)?;
        let transition = compare_fields(&previous_field, &current_field);
        writeln!(
            csv,
            "{},{},{},{},{},{},{:.17},{:.17},{:.17},{:.17}",
            causal_index - 1,
            causal_index,
            char::from(primitive.ascii()),
            domain_before,
            domain_after,
            transition.comparable,
            transition.fidelity,
            transition.chordal_distance,
            transition.aligned_residual_ratio,
            transition.cross_fraction
        )
        .map_err(|error| error.to_string())?;

        if primitive == Primitive::Q && transition.comparable && domain_before == 0 {
            pre_l_q_max = pre_l_q_max.max(transition.chordal_distance);
        }
        if primitive == Primitive::L && first_l_index.is_none() {
            first_l_index = Some(causal_index);
            pre_l_geometry = geometry(&state, &previous_field)?;
            first_l_geometry = geometry(&next, &current_field)?;
            old_norm_sq = layer_norm_sq(&next, 0)?;
        }
        if first_l_index == Some(causal_index - 1) && primitive == Primitive::B {
            post_l_b_c = active_point_real(&next, 1)?;
        }
        if first_l_index == Some(causal_index - 2) && primitive == Primitive::Q {
            first_post_l_q = transition;
        }

        state = next;
        previous_field = current_field;
    }
    csv.flush().map_err(|error| error.to_string())?;
    let first_l_index = first_l_index.ok_or_else(|| "first L not reached".to_string())?;
    write_summary(
        &output.join("rust_summary.json"),
        ticks,
        first_l_index,
        pre_l_geometry,
        first_l_geometry,
        pre_l_q_max,
        first_post_l_q,
        old_norm_sq,
        post_l_b_c,
        state.fingerprint(),
    )?;
    println!("{}", fs::read_to_string(output.join("rust_summary.json")).map_err(|error| error.to_string())?);
    Ok(())
}

fn main() {
    if let Err(error) = run() {
        eprintln!("oi7 first-L QGT probe failed: {error}");
        std::process::exit(1);
    }
}
