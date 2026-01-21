#[derive(Clone, PartialEq, Eq, Hash)]
pub struct Insn {
  pub mnem: String,
  pub ops : Vec<Operand>
}

#[derive(Clone, PartialEq, Eq, Hash)]
pub struct Operand {
  pub kind    : char,
  pub size    : usize,
  pub implicit: bool,
  pub name    : String
}


impl Insn {
  pub fn new(descr: &str) -> Result<Insn, String> {
    let mnem_ops = descr.rsplitn(2, ' ').collect::<Vec<&str>>();
  
    if mnem_ops.len() != 2 {
      return Err(format!("failed to parse instruction descriptor `{}`", descr))
    }

    let mut insn = Insn { mnem: mnem_ops[1].to_string(), ops: Vec::new() };
    insn.parse_operands(mnem_ops[0])?;
    Ok(insn)
  }


  pub fn to_funcname(&self) -> String {
    let mut fname = format!("{}", self.mnem);
    if self.ops.iter().filter(|op| !op.implicit).count() > 0 {
      fname.push('_');
    }
    for op in self.ops.iter() {
      if !op.implicit {
        fname.push_str(&format!("{}{}", op.kind, op.size));
      }
    }
    fname.replace(" ", "_")
  }


  pub fn explicit_ops(&self) -> Vec<Operand> {
    let mut ops = self.ops.clone();
    ops.retain(|op| !op.implicit);
    ops
  }


  pub fn implicit_ops(&self) -> Vec<Operand> {
    let mut ops = self.ops.clone();
    ops.retain(|op| op.implicit);
    ops
  }


  // ******************** Private methods ******************** //
  fn parse_explicit_operands(&mut self, explicit: &str) -> Result<(), String> {
    let explicit = format!("{}x", explicit);
    let mut descr = String::from("");
    for c in explicit.chars() {
      match c {
        'm' | 'r' | 'i' | 'x' => {
          if descr != "" {
            self.ops.push(Operand::new(&mut descr)?);
          }
          descr = String::from(c.to_string());
        },
        _ => descr.push(c)
      }
    }
    Ok(())
  }


  fn parse_implicit_operands(&mut self, implicit: &str) -> Result<(), String> {
    let descr = implicit.split(",").collect::<Vec<&str>>();
    for d in descr {
      self.ops.push(Operand::new(&d)?);
    }
    Ok(())
  }


  fn parse_operands(&mut self, descr: &str) -> Result<(), String> {
    let ops = descr.splitn(2, '(').collect::<Vec<&str>>();
    if ops.len() > 2 {
      return Err(format!("failed to parse operand list `{}`", descr));
    }

    let explicit = ops[0];
    self.parse_explicit_operands(&explicit)?;

    if ops.len() == 2 {
      let mut implicit = String::from(ops[1]);
      implicit.retain(|c| c != ')');
      self.parse_implicit_operands(&implicit)?;
    }

    Ok(())
  }
}


impl Operand {
  pub fn new(descr: &str) -> Result<Operand, String> {
    let mut op = Operand { kind: '?', size: 0, implicit: false, name: String::from("") };

    let descr = if descr.contains(".") {
      let tmp = descr.splitn(2, ".").collect::<Vec<&str>>();
      if tmp.len() != 2 {
        return Err(format!("failed to parse operand descriptor `{}`", descr));
      }
      op.name = String::from(tmp[0]);
      op.implicit = true;
      tmp[1]
    } else {
      descr
    };

    for c in descr.chars() {
      // TODO: support multi-digit operand size (or use hexadecimal operand size 0-9A-F)
      match c {
        'm' | 'r' | 'i' | 's' => op.kind = c,  // m = memory, r = register, i = immediate, s = stack
        '1'..='9'             => op.size = c.to_digit(10).unwrap_or(0) as usize,
        'R' | 'W'             => (),           // operand is read/written
        'p'                   => (),           // operand is used as a predicate
        _ => return Err(format!("operand descriptor contains invalid char `{}`", c))
      }
    }

    if op.kind == '?' || op.size == 0 {
      return Err(format!("invalid operand descriptor `{}`", descr));
    }

    Ok(op)
  }
}

