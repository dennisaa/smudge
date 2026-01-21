#include "pin.H"

/* Return the Pin register object for the operand indicated by op_idx */
LEVEL_BASE::REG INS_Reg (INS ins, UINT32 op_idx);

/* Return the Pin memory operand index for the operand indicated by op_idx */
INT32 INS_MemoryOpIndex (INS ins, UINT32 op_idx);

