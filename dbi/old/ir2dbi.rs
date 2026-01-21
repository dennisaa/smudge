use std::fs;
use std::io::{self, Write};
use std::env;
use std::path::Path;
use std::process::Command;


fn invoke_backend(ir: &str, dbi: &str) -> Result<(), String> {
  if !Path::new(ir).exists() {
    return Err(format!("{} does not exist", ir));
  }
 
  let dbi = format!("{}/ir2dbi-{}", dbi, dbi);
  let cmd = format!("{} {}", dbi, ir);
  let out = Command::new("sh").args(&["-c", &cmd]).output().map_err(|e| e.to_string())?;

  if !out.status.success() {
    return Err(String::from_utf8_lossy(&out.stderr).to_string());
  }
  io::stdout().write_all(&out.stdout)
    .and_then(|_| io::stderr().write_all(&out.stderr))
    .or(Err(format!("error printing output from `{}`", cmd)))
}


fn list_backends() {
  println!("\nAvailable DBI backends:");

  if let Ok(paths) = fs::read_dir("./") {
    for entry in paths {
      if entry.is_err() {
        continue;
      }
      let entry = entry.unwrap();
      if let Ok(file_type) = entry.file_type() {
        if file_type.is_dir() {
          println!("  {}", entry.file_name().to_string_lossy());
        }
      }
    }
  };
}


fn print_usage(cmd: &String) {
  println!("Usage: {} <taint IR file> <DBI name>", cmd);
  list_backends();
}


fn main() {
  let args: Vec<String> = env::args().collect();

  match args.len() {
    3 => {
      let ir  = &args[1];
      let dbi = &args[2];
      if let Err(e) = invoke_backend(ir, dbi) {
        io::stdout().flush().unwrap();
        io::stderr().flush().unwrap();
        eprintln!("Error: {}", e);
        std::process::exit(1);
      }
    },
    _ => print_usage(&args[0])
  };
}

