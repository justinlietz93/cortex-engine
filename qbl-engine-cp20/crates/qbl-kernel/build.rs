use std::env;
use std::path::{Path, PathBuf};
use std::process::Command;

fn execute(mut command: Command, description: &str) {
    let status = command
        .status()
        .unwrap_or_else(|error| panic!("failed to execute {description}: {error}"));
    assert!(status.success(), "{description} exited with {status}");
}

fn compile_assembly(cc: &str, source: &Path, object: &Path) {
    let mut command = Command::new(cc);
    command.arg("-c").arg("-fPIC").arg(source).arg("-o").arg(object);
    execute(command, "assembly compiler");
}

fn compile_c(cc: &str, root: &Path, source: &Path, object: &Path) {
    let mut command = Command::new(cc);
    command
        .arg("-std=c11")
        .arg("-O3")
        .arg("-Wall")
        .arg("-Wextra")
        .arg("-Werror")
        .arg("-pedantic")
        .arg("-fPIC")
        .arg(format!("-I{}", root.join("include").display()))
        .arg("-c")
        .arg(source)
        .arg("-o")
        .arg(object);
    execute(command, "C compiler");
}

fn main() {
    let manifest_dir = PathBuf::from(
        env::var_os("CARGO_MANIFEST_DIR").expect("CARGO_MANIFEST_DIR is not set"),
    );
    let root = manifest_dir
        .parent()
        .and_then(Path::parent)
        .expect("workspace root is missing");
    let out_dir = PathBuf::from(env::var_os("OUT_DIR").expect("OUT_DIR is not set"));

    let sources = [
        root.join("asm/x86_64/qbl_b_u64.S"),
        root.join("asm/x86_64/qbl_inspect_u64.S"),
        root.join("asm/x86_64/qbl_step_u64.S"),
        root.join("asm/x86_64/qbl_step_wide_v0.S"),
    ];
    let objects = [
        out_dir.join("qbl_b_u64.o"),
        out_dir.join("qbl_inspect_u64.o"),
        out_dir.join("qbl_step_u64.o"),
        out_dir.join("qbl_step_wide_v0.o"),
    ];
    let snapshot_source = root.join("native/persistence/qbl_snapshot.c");
    let snapshot_object = out_dir.join("qbl_snapshot.o");
    let archive = out_dir.join("libqbl_kernel_native.a");

    let cc = env::var("CC").unwrap_or_else(|_| "cc".to_owned());
    let ar = env::var("AR").unwrap_or_else(|_| "ar".to_owned());

    for (source, object) in sources.iter().zip(objects.iter()) {
        compile_assembly(&cc, source, object);
    }
    compile_c(&cc, root, &snapshot_source, &snapshot_object);

    let mut archive_command = Command::new(&ar);
    archive_command
        .arg("crs")
        .arg(&archive)
        .args(&objects)
        .arg(&snapshot_object);
    execute(archive_command, "archiver");

    for source in &sources {
        println!("cargo:rerun-if-changed={}", source.display());
    }
    println!("cargo:rerun-if-changed={}", snapshot_source.display());
    println!("cargo:rerun-if-changed={}", root.join("include/qbl_abi.h").display());
    println!("cargo:rerun-if-changed={}", root.join("include/qbl_wide_v0.h").display());
    println!("cargo:rustc-link-search=native={}", out_dir.display());
    println!("cargo:rustc-link-lib=static=qbl_kernel_native");
}
