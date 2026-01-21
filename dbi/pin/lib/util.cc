#include "pin.H"


LEVEL_BASE::REG
INS_Reg(INS ins, UINT32 op_idx)
{
  size_t i, n;

  if(op_idx >= INS_OperandCount(ins)) return REG_INVALID();
  if(!INS_OperandIsReg(ins, op_idx))  return REG_INVALID();

  n = 0;
  if(INS_OperandRead(ins, op_idx)) {
    for(i = 0; i < op_idx; i++) {
      if(INS_OperandRead(ins, i)) n++;
    }
    return INS_RegR(ins, n);
  }
  if(INS_OperandWritten(ins, op_idx)) {
    for(i = 0; i < op_idx; i++) {
      if(INS_OperandWritten(ins, i)) n++;
    }
    return INS_RegW(ins, n);
  }

  return REG_INVALID();
}


INT32
INS_MemoryOpIndex(INS ins, UINT32 op_idx)
{
  unsigned i, n;

  n = 0;
  for(i = 0; i < INS_OperandCount(ins) && i <= op_idx; i++) {
    if(INS_OperandIsMemory(ins, i)) {
      if(i == op_idx) {
        return (INT32)n;
      } else {
        n++;
      }
    }
  }

  return -1;
}

