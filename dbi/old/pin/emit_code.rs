
pub mod pin {
  use std::collections::BTreeMap;
  use std::cmp::Ordering;

  use insn::Insn;


  #[derive(Clone, Hash)]
  enum TaintOp {
    Constant { op: String, mask: String },
    TmpVar   { op: String, mask: String },
    BitOp    { op: String, mask: String },
    ByteOp   { op: String, mask: String },
    LeaOp    { op: String, mask: String },
    ClearOp  { op: String, mask: String }
  }


  impl Ord for TaintOp {
    fn cmp(&self, other: &Self) -> Ordering {
      fn op2kind(op: &TaintOp) -> u32 {
        // Distinguish between tmp vars and other kinds of taint op because
        // tmp vars need to be defined before the operations that use them
        match op {
          TaintOp::TmpVar { op: _, mask: _ } => 0,
          _                                  => 1
        }
      }

      fn op2str(op: &TaintOp) -> String {
        match op {
            TaintOp::Constant { op, mask } 
          | TaintOp::TmpVar   { op, mask } 
          | TaintOp::BitOp    { op, mask }
          | TaintOp::ByteOp   { op, mask } 
          | TaintOp::LeaOp    { op, mask } 
          | TaintOp::ClearOp  { op, mask } => String::from(format!("{} {}", op, mask))
        }
      }

      let kind_self  = op2kind(self);
      let kind_other = op2kind(other);

      if kind_self != kind_other {
        return kind_self.cmp(&kind_other);
      } else {
        return op2str(self).cmp(&op2str(other));
      }
    }
  }

  impl PartialOrd for TaintOp {
    fn partial_cmp(&self, other: &Self) -> Option<Ordering> {
      Some(self.cmp(other))
    }
  }

  impl PartialEq for TaintOp {
    fn eq(&self, other: &Self) -> bool {
      self.cmp(other) == Ordering::Equal
    }
  }

  impl Eq for TaintOp {}


  pub fn emit_header() {
    println!(r#"
#include <stdio.h>
#include <string>

#include "pin.H""#);
  }


  pub fn emit_taint_rules(insn: &Insn, rules: &Vec<&str>) -> Result<(), String> {
    let mut ops = insn.explicit_ops();
    ops.append(&mut insn.implicit_ops());

    let mut params = String::from("");
    for (i, op) in ops.iter().enumerate() {
      let param_type = match op.kind {
        'r' => "UINT32",
        'm' => "ADDRINT",
        _   => "void*"
      };
      if i > 0 {
        params.push_str(", ");
      }
      params.push_str(&format!("{} op{}", param_type, i));
    }

    println!(r#"
void taint_{}({}) {{"#, insn.to_funcname(), params);

    let (eq_rules, or_rules) = parse_taint_rules(insn, &rules)?;
    for (dst, src) in eq_rules {
      emit_taint_transfer(&dst, &src);
    }
    for (dst, src) in or_rules {
      emit_taint_transfer(&dst, &src);
    }

    println!("}}");

    Ok(())
  }


  pub fn emit_instrum_header() {
    println!(r#"
void
ins_inspect(INS ins)
{{
	std::string disasm = INS_Disassemble(ins);

	if(0) {{}}"#);
  }


  pub fn emit_instrum_call(insn: &Insn, is_predicated: bool) {
    // XXX: Let Pin handle instruction predicates rather than deciding manually 
    //      when (not) to propagate taint
    let insert_fn = if is_predicated { 
      "INS_InsertPredicatedCall" 
    } else { 
      "INS_InsertCall" 
    };

    let ops = insn.explicit_ops();
    let mut op_condition_list = String::from("");
    for (i, op) in ops.iter().enumerate() {
      let kind_name = match op.kind {
        'r' => "Reg",
        'm' => "Memory",
        'i' => "Immediate",
        _   => "?"
      };
      assert!(kind_name != "?"); // Should always be true, unless Operand::new() is broken

      op_condition_list.push_str(
        &format!("\n\t\t\t&& INS_OperandIs{}(ins, {}) && (INS_OperandWidth(ins, {}) == {})", 
                 kind_name, i, i, op.size*8));
    }

    let mut instrum_args = String::from("");
    for (i, op) in ops.iter().enumerate() {
      let arg = match op.kind {
        'r' => format!("IARG_UINT32, INS_OperandReg(ins, {})", i),
        'm' => format!("IARG_MEMORYOP_EA, {}", i),
        _   => String::from("") // No need to pass immediates, as they can't be tainted
      };
      if !arg.is_empty() {
        instrum_args.push_str(&format!("\n\t\t\t\t{},", arg));
      }
    }

    for op in insn.implicit_ops() {
      let arg = format!("IARG_UINT32, LEVEL_BASE::REG::REG_{}", op.name.to_uppercase());
      instrum_args.push_str(&format!("\n\t\t\t\t{},", arg));
    }

    println!(r#"
	else if((disasm.rfind("{} ", 0) == 0) && (INS_OperandCount(ins) == {}) {})
		{}(ins, IPOINT_BEFORE, (AFUNPTR)taint_{}, {} IARG_END);"#, 
             insn.mnem, ops.len(), op_condition_list,
             insert_fn, insn.to_funcname(), instrum_args);
  }


  pub fn emit_instrum_footer() {
    println!(r#"
	else fprintf(stderr, "Warning: Not instrumenting unknown instruction %s", disasm.c_str());
}}"#);
  }


  // ******************** Private functions ******************** //
  fn emit_taint_transfer(dst: &TaintOp, src: &Vec<TaintOp>) {
    let src: Vec<&str> = src.iter()
                            .map(|s| match s {
                                TaintOp::Constant { op, mask: _ } 
                              | TaintOp::TmpVar   { op, mask: _ } 
                              | TaintOp::BitOp    { op, mask: _ } 
                              | TaintOp::ByteOp   { op, mask: _ }
                              | TaintOp::LeaOp    { op, mask: _ }
                              | TaintOp::ClearOp  { op, mask: _ } => &op[..] 
                            })
                            .collect();

    match dst {
      // The !! maps the joined source operands to a single bit: 1 if the
      // combined sources form a non-zero value, zero otherwise.
      // An alternative implementation could use the ternary operator.

      TaintOp::TmpVar   { op, mask } => println!("\tUINT64 {} = {} & (!!({})*{});",
                                                 op, mask, src.join(" | "), mask),
      TaintOp::BitOp    { op, mask } => println!("\t{}        = {} & (!!({})*{});", 
                                                 op, mask, src.join(" | "), mask),
      TaintOp::ByteOp   { op, mask } => println!("\t{}        = {} & ({});", 
                                                 op, mask, src.join(" | ")),
      TaintOp::LeaOp    { op, mask } => println!("\t{}        = {} & ({});",
                                                 op, mask, src.join(" | ")),
      TaintOp::ClearOp  { op, mask } => println!("\t{}        = {};", 
                                                 op, src.join("")),
      TaintOp::Constant { op, mask } => println!("\t{};", op)
    };
  }


  fn parse_taint_slot(insn: &Insn, idx: usize) -> String {
    let dst = &insn.ops.get(idx);
    if dst.is_none() {
      return String::from("?");
    }

    match dst.unwrap().kind {
      'r' => String::from(format!("vcpu.regs[op{}]", idx)),
      'm' => String::from(format!("taintmap[op{}]", idx)),
      's' => String::from(format!("taintmap[TOS]")), // FIXME: proper way to handle instructions that touch the stack
      _   => { eprintln!("unknown dst kind {}", dst.unwrap().kind); String::from("?") }
    }
  }


  fn size_to_access_type(sz: usize) -> String {
    match sz {
      1             => String::from("uint8_t"),
      2             => String::from("uint16_t"),
      4 | 3         => String::from("uint32_t"),
      8 | 7 | 6 | 5 => String::from("uint64_t"),
      _ => String::from("?")
    }
  }


  fn size_to_access_mask(sz: usize) -> String {
    match sz {
      1 => String::from("0xff"),
      2 => String::from("0xffff"),
      3 => String::from("0xffffff00"),
      4 => String::from("0xffffffff"),
      5 => String::from("0xffffffffff000000"),
      6 => String::from("0xffffffffffff0000"),
      7 => String::from("0xffffffffffffff00"),
      8 => String::from("0xffffffffffffffff"),
      _ => String::from("?")
    }
  }


  fn parse_taint_op_clear(insn: &Insn, taint_op: &str, rule: &str) -> Result<TaintOp, String> {
    let idx = taint_op.split(")").collect::<Vec<&str>>()[0].to_string()
                      .split("(").collect::<Vec<&str>>()[1].to_string()
                      .parse::<usize>().unwrap_or(std::usize::MAX);
    if idx == std::usize::MAX {
      return Err(format!("invalid taint rule (1) `{}`", rule));
    }

    let taint_slot = parse_taint_slot(insn, idx);

    if taint_slot == "?" {
      return Err(format!("invalid taint rule (2) `{}`", rule));
    }

    let op_sz = insn.ops.get(idx).unwrap().size;
    let access_type = size_to_access_type(op_sz);
    let access_mask = size_to_access_mask(op_sz);

    Ok(TaintOp::ClearOp {
      op: String::from(format!("*(({}*)&(((char*)&{})[{}]))", 
                       access_type, taint_slot, 0)),
      mask: access_mask
    })
  }


  fn parse_taint_op_tmp(insn: &Insn, taint_op: &str, rule: &str) -> Result<TaintOp, String> {
    if taint_op.len() < 5 {
      return Err(format!("invalid taint rule (3) `{}`", rule));
    }

    let name = &taint_op[1..];

    Ok(TaintOp::TmpVar { op: name.to_string(), mask: String::from("0xffffffffffffffff") })
  }


  fn parse_taint_op_bit(insn: &Insn, taint_op: &str, rule: &str) -> Result<TaintOp, String> {
    // Bit-level tainting (e.g. for flags)

    if taint_op.len() < 3 {
      return Err(format!("invalid taint rule (4) `{}`", rule));
    }

    let idx = taint_op[..1].parse::<usize>().unwrap_or(std::usize::MAX);
    let bit = taint_op[2..].parse::<usize>().unwrap_or(std::usize::MAX);
    if bit == std::usize::MAX {
      return Err(format!("invalid taint rule (5) `{}`", rule));
    }

    let access_mask = format!("0x{:x}", 0x1 << bit);

    Ok(TaintOp::BitOp { op: parse_taint_slot(insn, idx), mask: access_mask })
  }


  fn parse_taint_op_lea(insn: &Insn, taint_op: &str, rule: &str) -> Result<TaintOp, String> {
    if taint_op.len() != 2 {
      return Err(format!("invalid taint rule (6) `{}`; taint op `{}` has invalid length", rule, taint_op));
    }

    let idx = taint_op[1..].parse::<usize>().unwrap_or(std::usize::MAX);

    let taint_slot = parse_taint_slot(insn, idx);

    if taint_slot == "?" {
      return Err(format!("invalid taint rule (7) `{}`; idx = {}, taint slot = {}", 
                 rule, idx, taint_slot));
    }

    Ok(TaintOp::LeaOp {
      op: String::from(format!("(TODO: lea_op)")), // FIXME
      mask: String::from("0xffffffffffffffff")
    })
  }


  fn parse_taint_op_byte(insn: &Insn, taint_op: &str, rule: &str) -> Result<TaintOp, String> {
    if taint_op.len() != 6 {
      return Err(format!("invalid taint rule (8) `{}`; taint op `{}` has invalid length", rule, taint_op));
    }

    let idx   = taint_op[..1].parse::<usize>().unwrap_or(std::usize::MAX);
    let range = taint_op[2..5].split(":").collect::<Vec<&str>>();
    let i     = range[0].parse::<i32>().unwrap_or(0);
    let j     = range[1].parse::<i32>().unwrap_or(0);

    let access_type = size_to_access_type((j-i) as usize);
    let access_mask = size_to_access_mask((j-i) as usize);

    let taint_slot = parse_taint_slot(insn, idx);

    if taint_slot == "?" || access_type == "?" || access_mask == "?" {
      return Err(format!("invalid taint rule (9) `{}; idx = {}, taint slot = {}, access type = {}, access mask = {}`", 
                 rule, idx, taint_slot, access_type, access_mask));
    }

    Ok(TaintOp::ByteOp {
      op: String::from(format!("*(({}*)&(((char*)&{})[{}]))", 
                       access_type, taint_slot, i)),
      mask: access_mask
    })
  }


  fn parse_taint_op(insn: &Insn, taint_op: &str, rule: &str) -> Result<TaintOp, String> {
    if taint_op.contains("clear(") {
      return parse_taint_op_clear(insn, taint_op, rule);
    } else if taint_op.contains("$") {
      return parse_taint_op_tmp(insn, taint_op, rule);
    } else if taint_op.contains(".") {
      return parse_taint_op_bit(insn, taint_op, rule);
    } else if taint_op.contains("@") {
      return parse_taint_op_lea(insn, taint_op, rule);
    } else {
      return parse_taint_op_byte(insn, taint_op, rule);
    }
  }


  fn parse_taint_rules(insn: &Insn, rules: &Vec<&str>) 
                       -> Result<(BTreeMap<TaintOp, Vec<TaintOp>>, BTreeMap<TaintOp, Vec<TaintOp>>), String> {
    let mut eq_rules: BTreeMap<TaintOp, Vec<TaintOp>> = BTreeMap::new();
    let mut or_rules: BTreeMap<TaintOp, Vec<TaintOp>> = BTreeMap::new();

    for r in rules {
      // Remove predicate condition if(...) because we leave predicate handling to Pin
      // FIXME this is a dirty hack; what we really need to do is find the close paren for the if(...)
      let r = 
        if r.contains("clear(") {
          r.splitn(2, ")").collect::<Vec<&str>>()[1].trim().to_string()
        } else {
          r.rsplitn(2, ")").collect::<Vec<&str>>()[0].trim().to_string()
        };

      if r.contains("|=") || r.contains("|~") {
        let delim = if r.contains("|=") { "|=" } else { "|~" };
        let mut kv = r.split(delim).collect::<Vec<&str>>();
        kv.resize_with(2, Default::default);
        for v in kv[1].split("|") {
          or_rules.entry(parse_taint_op(insn, kv[0].trim(), &r)?)
                  .or_default().push(parse_taint_op(insn, v.trim(), &r)?);
        }

      } else if r.contains("=") || r.contains("~") {
        let delim = if r.contains("=") { "=" } else { "~" };
        let mut kv = r.split(delim).collect::<Vec<&str>>();
        kv.resize_with(2, Default::default);
        for v in kv[1].split("|") {
          eq_rules.entry(parse_taint_op(insn, kv[0].trim(), &r)?)
                  .or_default().push(parse_taint_op(insn, v.trim(), &r)?);
        }

      } else if r.contains("clear(") {
        eq_rules.entry(parse_taint_op(insn, &r, &r)?)
                .or_default().push(TaintOp::Constant{ op: String::from("0"), mask: String::from("") });

      }
    }

    Ok((eq_rules, or_rules))
  }
}

