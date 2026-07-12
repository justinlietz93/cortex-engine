use std::env;
use std::path::{Path, PathBuf};
use std::process::Command;

fn run(program: &str, args: &[&Path]) {
    let status = Command::new(program)
        .args(args)
        .status()
        .unwrap_or_else(|error| panic!("failed to execute {program}: {error}"));
    assert!(status.success(), "{program} exited with {status}");
}

fn compile(cc: &str, source: &Path, object: &Path) {
    let status = Command::new(cc)
        .arg("-c")
        .arg("-fPIC")
        .arg(source)
        .arg("-o")
        .arg(object)
        .status()
        .unwrap_or_else(|error| panic!("failed to execute {cc}: {error}"));
    assert!(status.success(), "{cc} exited with {status}");
}

fn main() {
    let manifest_dir = PathBuf::from(
        env::var_os("CARGO_MANIFEST_DIR").expect("CARGO_MANIFEST_DIR is not set"),
    );
    let root = manifest_dir
        .parent()
        .and_then(Path::parent)
        .expect("workspace root is missing");
    let b_assembly = root.join("asm/x86_64/qbl_b_u64.S");
    let inspect_assembly = root.join("asm/x86_64/qbl_inspect_u64.S");
    let step_assembly = root.join("asm/x86_64/qbl_step_u64.S");
    let out_dir = PathBuf::from(env::var_os("OUT_DIR").expect("OUT_DIR is not set"));
    let b_object = out_dir.join("qbl_b_u64.o");
    let inspect_object = out_dir.join("qbl_inspect_u64.o");
    let step_object = out_dir.join("qbl_step_u64.o");
    let archive = out_dir.join("libqbl_kernel_asm.a");

    let cc = env::var("CC").unwrap_or_else(|_| "cc".to_owned());
    let ar = env::var("AR").unwrap_or_else(|_| "ar".to_owned());

    compile(&cc, &b_assembly, &b_object);
    compile(&cc, &inspect_assembly, &inspect_object);
    compile(&cc, &step_assembly, &step_object);
    run(
        &ar,
        &[
            Path::new("crus"),
            &archive,
            &b_object,
            &inspect_object,
            &step_object,
        ],
    );

    println!("cargo:rerun-if-changed={}", b_assembly.display());
    println!("cargo:rerun-if-changed={}", inspect_assembly.display());
    println!("cargo:rerun-if-changed={}", step_assembly.display());
    println!("cargo:rustc-link-search=native={}", out_dir.display());
    println!("cargo:rustc-link-lib=static=qbl_kernel_asm");
}
