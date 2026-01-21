use std::env;
use std::path::Path;
use std::collections::HashMap;

mod insn;
mod emit_code;
use insn::Insn;


fn read_ir_file(ir: &str) -> Result< Vec<String>, String> {
  if !Path::new(ir).exists() {
    return Err(format!("file `{}` does not exist", ir));
  }

  let s = std::fs::read_to_string(ir).map_err(|e| e.to_string())?;
  Ok(s.lines().map(String::from).collect())
}


fn config_granularity(lines: &Vec<String>) -> Result<(), String> {
  let line = lines.get(0).ok_or(String::from("empty taint IR file"))?;

  if !line.starts_with("# granularity") {
    Err(String::from("taint granularity not defined"))
  } else if line != "# granularity: B" {
    Err(String::from("unsupported granularity"))
  } else {
    Ok(())
  }
}


fn is_special_case(line: &str) -> bool {
  line.starts_with("pre(")
}


fn is_tmp_store(line: &str) -> bool {
  line.starts_with("$")
}


fn is_taint_rule(line: &str) -> bool {
  line.starts_with("if(")
}


fn is_predicated(rules: &Vec<&str>) -> bool {
  rules.iter().filter(|r| is_taint_rule(r) && !r.starts_with("if(T)")).count() > 0
}


fn parse_insn(line: &str) -> Result<Insn, String> {
  if is_special_case(line) || is_tmp_store(line) || is_taint_rule(line) {
    return Err(format!("orphaned line `{}`, expected instruction", line));
  }

  let mut descr = String::from(line);
  descr.retain(|c| c != '{');

  Ok(Insn::new(descr.trim())?)
}


fn collect_taint_rules(lines: &mut Vec<String>) -> Result<HashMap<Insn, Vec<&str>>, String> {
  let mut lines = lines.iter()
                       .map(|l| l.trim())
                       .filter(|l| !l.is_empty() && !l.starts_with("#"));
  let mut taint_rules: HashMap<Insn, Vec<&str>> = HashMap::new();

  while let Some(line) = lines.next() {
    if is_special_case(line) {
      // TODO: parse corner case

      eprintln!("TODO: handle special case {}", line);
    } else {
      let insn  = parse_insn(&line)?;
      let rules = taint_rules.entry(insn).or_default();

      for line in lines.by_ref().take_while(|l| is_tmp_store(l) || is_taint_rule(l)) {
        rules.push(line);
      }
    }
  }

  Ok(taint_rules)
}


fn emit_dbi_rules(ir: &str) -> Result<(), String> {
  let mut lines = read_ir_file(ir)?;

  config_granularity(&lines)?;
  let taint_rules = collect_taint_rules(&mut lines)?;

  emit_code::pin::emit_header();

  for (insn, rules) in &taint_rules {
    emit_code::pin::emit_taint_rules(&insn, &rules)?;
  }

  emit_code::pin::emit_instrum_header();
  for (insn, rules) in &taint_rules {
    emit_code::pin::emit_instrum_call(&insn, is_predicated(&rules));
  }
  emit_code::pin::emit_instrum_footer();

  Ok(())
}


fn usage(cmd: &str) -> String {
  format!("Usage: {} <taint IR file>", cmd)
}


fn main() {
  let args: Vec<String> = env::args().collect();

  match args.len() {
    2 => {
      if let Err(e) = emit_dbi_rules(&args[1]) {
        eprintln!("({}) {}", &args[0], e);
        std::process::exit(1);
      }
    },
    _ => {
      eprintln!("({}) {}", &args[0], usage(&args[0]));
      std::process::exit(1);
    }
  }
}

