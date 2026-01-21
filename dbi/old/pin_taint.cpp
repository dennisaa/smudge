
#include <stdio.h>
#include <string>

#include "pin.H"

void taint_add_r8i8(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x800);
}

void taint_mul_r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3, UINT32 op4) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp2 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[0]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[1]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[2]))        = 0xff & (tmp1);
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[3]))        = 0xff & (tmp1);
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	vcpu.regs[op3]        = 0x1 & (!!(tmp2)*0x1);
	vcpu.regs[op3]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x4);
	vcpu.regs[op3]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op3]        = 0x800 & (!!(tmp2)*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[1]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[2]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])));
}

void taint_add_r4i4(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x800);
}

void taint_cmovne_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_jmp_r8(UINT32 op0, UINT32 op1) {
	*((uint32_t*)&(((char*)&vcpu.regs[op1])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op0])[0])));
}

void taint_mov_r4m4(UINT32 op0, ADDRINT op1, UINT32 op2) {
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_lea_r8m8(UINT32 op0, ADDRINT op1) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & ((TODO: lea_op));
}

void taint_movsxd_r8r4(UINT32 op0, UINT32 op1, UINT32 op2) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0xffffffffffffffff);
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[4]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[5]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[6]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[7]))        = 0xff & (tmp0);
}

void taint_mov_r4m4(UINT32 op0, ADDRINT op1) {
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_mov_r8r8(UINT32 op0, UINT32 op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_mul_r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (tmp1);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (tmp1);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (tmp1);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (tmp1);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[4]))        = 0xff & (tmp1);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[1]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[2]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])));
}

void taint_setne_m1(ADDRINT op0, UINT32 op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&taintmap[op0])[0]))        = 0xff & (vcpu.regs[op1]);
}

void taint_cmp_r4m4(UINT32 op0, ADDRINT op1, UINT32 op2) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp1)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])))*0x800);
}

void taint_cmp_m1i1(ADDRINT op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_mov_m4i4(ADDRINT op0, void* op1) {
	*((uint32_t*)&(((char*)&taintmap[op0])[0]))        = 0;
}

void taint_mov_m4i4(ADDRINT op0, void* op1, UINT32 op2) {
	*((uint32_t*)&(((char*)&taintmap[op0])[0]))        = 0;
}

void taint_mov_m8i8(ADDRINT op0, void* op1) {
	*((uint64_t*)&(((char*)&taintmap[op0])[0]))        = 0;
}

void taint_cmp_r1r1(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_mov_r8m8(UINT32 op0, ADDRINT op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_sar_r8i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x80);
}

void taint_shr_r4r1(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	UINT64 tmp2 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp2)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp2)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp1)*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (tmp2);
}

void taint_sar_r8i8(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x80);
}

void taint_sub_r8i8(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x800);
}

void taint_mov_m4r4(ADDRINT op0, UINT32 op1) {
	*((uint32_t*)&(((char*)&taintmap[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_mov_m1i1(ADDRINT op0, void* op1) {
	*((uint8_t*)&(((char*)&taintmap[op0])[0]))        = 0;
}

void taint_pop_r8(UINT32 op0, UINT32 op1, UINT32 op2, void* op3) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&taintmap[TOS])[0])));
}

void taint_sub_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp1)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
}

void taint_and_r1r1(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_neg_r4(UINT32 op0, UINT32 op1, UINT32 op2) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0xffffffffffffffff);
	vcpu.regs[op1]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op1]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op1]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op1]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op1]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op1]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x800);
}

void taint_test_m1i1(ADDRINT op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
}

void taint_mov_r4r4(UINT32 op0, UINT32 op1, UINT32 op2) {
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_shr_r4i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[1])))*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[2])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x40);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x800);
}

void taint_shr_r2i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[1])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_test_m1r1(ADDRINT op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
}

void taint_or_r4i4(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x4);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x80);
}

void taint_and_m4i4(ADDRINT op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op0])[1])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[3])))*0x80);
}

void taint_shr_r8i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x40);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x800);
}

void taint_shl_r4r1(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	UINT64 tmp2 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp2)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (tmp2);
}

void taint_call_r8(UINT32 op0, UINT32 op1, UINT32 op2, void* op3) {
	*((uint32_t*)&(((char*)&vcpu.regs[op2])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op0])[0])));
}

void taint_cmove_r4r4(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_cmove_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_mov_r8i8(UINT32 op0, void* op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0;
}

void taint_mov_m8r8(ADDRINT op0, UINT32 op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&taintmap[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_lea_r4m4(UINT32 op0, ADDRINT op1, UINT32 op2) {
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & ((TODO: lea_op));
}

void taint_cmp_r8i8(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x800);
}

void taint_mov_m1r1(ADDRINT op0, UINT32 op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&taintmap[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_mov_m8i8(ADDRINT op0, void* op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&taintmap[op0])[0]))        = 0;
}

void taint_seta_r1(UINT32 op0, UINT32 op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (vcpu.regs[op1] | vcpu.regs[op1]);
}

void taint_cmp_m1r1(ADDRINT op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_setb_r1(UINT32 op0, UINT32 op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (vcpu.regs[op1]);
}

void taint_movzx_r4m2(UINT32 op0, ADDRINT op1, UINT32 op2) {
	*((uint16_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffff & (*((uint16_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_mov_m2r2(ADDRINT op0, UINT32 op1, UINT32 op2) {
	*((uint16_t*)&(((char*)&taintmap[op0])[0]))        = 0xffff & (*((uint16_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_sete_r1(UINT32 op0, UINT32 op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (vcpu.regs[op1]);
}

void taint_shl_r8i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_add_r4r4(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])));
}

void taint_mov_m1r1(ADDRINT op0, UINT32 op1) {
	*((uint8_t*)&(((char*)&taintmap[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_movabs_r8i8(UINT32 op0, void* op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0;
}

void taint_movsx_r4r1(UINT32 op0, UINT32 op1, UINT32 op2) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (tmp0);
}

void taint_add_r1r1(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_shr_r1i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_shl_r4i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_shl_r8r1(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	UINT64 tmp2 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp2)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[4]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[5]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[6]))        = 0xff & (tmp2);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[7]))        = 0xff & (tmp2);
}

void taint_sub_r4i4(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x800);
}

void taint_test_m4i4(ADDRINT op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[1])))*0x40);
}

void taint_test_r1r1(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
}

void taint_cmp_m4i4(ADDRINT op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op0])[1])) | *((uint8_t*)&(((char*)&taintmap[op0])[2])) | *((uint8_t*)&(((char*)&taintmap[op0])[3])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[3])))*0x800);
}

void taint_test_r4i4(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])))*0x40);
}

void taint_and_r1m1(UINT32 op0, ADDRINT op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_test_r4r4(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x80);
}

void taint_xor_r4r4(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x80);
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_mov_m1i1(ADDRINT op0, void* op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&taintmap[op0])[0]))        = 0;
}

void taint_mov_r4i4(UINT32 op0, void* op1, UINT32 op2) {
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0;
}

void taint_repe_cmpsb_m1m1(ADDRINT op0, ADDRINT op1, UINT32 op2, UINT32 op3, UINT32 op4) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x10000 & (!!(tmp0)*0x10000);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void taint_cmp_m8i8(ADDRINT op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op0])[1])) | *((uint8_t*)&(((char*)&taintmap[op0])[6])) | *((uint8_t*)&(((char*)&taintmap[op0])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[7])))*0x800);
}

void taint_cmp_m8r8(ADDRINT op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op0])[1])) | *((uint8_t*)&(((char*)&taintmap[op0])[2])) | *((uint8_t*)&(((char*)&taintmap[op0])[3])) | *((uint8_t*)&(((char*)&taintmap[op0])[4])) | *((uint8_t*)&(((char*)&taintmap[op0])[5])) | *((uint8_t*)&(((char*)&taintmap[op0])[6])) | *((uint8_t*)&(((char*)&taintmap[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp1)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x800);
}

void taint_bt_r4r4(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x1);
}

void taint_mov_m8r8(ADDRINT op0, UINT32 op1) {
	*((uint64_t*)&(((char*)&taintmap[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_movzx_r4m1(UINT32 op0, ADDRINT op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_rep_stosq_m8r8(ADDRINT op0, UINT32 op1, UINT32 op2, UINT32 op3, UINT32 op4) {
	*((uint64_t*)&(((char*)&taintmap[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_sbb_r8i8(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x800);
}

void taint_test_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x80);
}

void taint_add_r8m8(UINT32 op0, ADDRINT op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[4])) | *((uint8_t*)&(((char*)&taintmap[op1])[5])) | *((uint8_t*)&(((char*)&taintmap[op1])[6])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[4])) | *((uint8_t*)&(((char*)&taintmap[op1])[5])) | *((uint8_t*)&(((char*)&taintmap[op1])[6])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[4])) | *((uint8_t*)&(((char*)&taintmap[op1])[5])) | *((uint8_t*)&(((char*)&taintmap[op1])[6])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[4]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[4])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[5]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[4])) | *((uint8_t*)&(((char*)&taintmap[op1])[5])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[6]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[4])) | *((uint8_t*)&(((char*)&taintmap[op1])[5])) | *((uint8_t*)&(((char*)&taintmap[op1])[6])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[7]))        = 0xff & (*((uint8_t*)&(((char*)&taintmap[op1])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[1])) | *((uint8_t*)&(((char*)&taintmap[op1])[2])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[4])) | *((uint8_t*)&(((char*)&taintmap[op1])[5])) | *((uint8_t*)&(((char*)&taintmap[op1])[6])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])));
}

void taint_push_m8(ADDRINT op0, UINT32 op1, UINT32 op2, void* op3) {
	*((uint64_t*)&(((char*)&taintmap[TOS])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&taintmap[op0])[0])));
}

void taint_and_r4r4(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])))*0x80);
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_bt_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x1);
}

void taint_or_r4m4(UINT32 op0, ADDRINT op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&taintmap[op1])[3])))*0x80);
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_push_r8(UINT32 op0, UINT32 op1, UINT32 op2, void* op3) {
	*((uint64_t*)&(((char*)&taintmap[TOS])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&vcpu.regs[op0])[0])));
}

void taint_div_r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3, UINT32 op4) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[7])))*0xffffffffffffffff);
	vcpu.regs[op3]        = 0x10000 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[7])))*0x10000);
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[0]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[1]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[2]))        = 0xff & (tmp0);
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op1])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op2])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[1]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[2]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
	*((uint8_t*)&(((char*)&vcpu.regs[op2])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
}

void taint_push_m8(ADDRINT op0, UINT32 op1, void* op2) {
	*((uint64_t*)&(((char*)&taintmap[TOS])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&taintmap[op0])[0])));
}

void taint_movzx_r4r1(UINT32 op0, UINT32 op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_cmp_r8m8(UINT32 op0, ADDRINT op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp1)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x800);
}

void taint_add_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp1)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
}

void taint_cmovne_r4r4(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	*((uint32_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_mov_m4r4(ADDRINT op0, UINT32 op1, UINT32 op2) {
	*((uint32_t*)&(((char*)&taintmap[op0])[0]))        = 0xffffffff & (*((uint32_t*)&(((char*)&vcpu.regs[op1])[0])));
}

void taint_mov_r8m8(UINT32 op0, ADDRINT op1) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_movaps_m6r6(ADDRINT op0, UINT32 op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&taintmap[op0])[0]))        = 0;
}

void taint_shr_r8i8(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x1 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x40);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])))*0x800);
}

void taint_cmp_r4i4(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp1)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp1)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp1)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x800);
}

void taint_and_r4i4(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x80);
}

void taint_cmp_m1i1(ADDRINT op0, void* op1, UINT32 op2) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&taintmap[op0])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
}

void taint_imul_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[1]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[2]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[3]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[4]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[5]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[6]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])));
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[7]))        = 0xff & (*((uint8_t*)&(((char*)&vcpu.regs[op1])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])));
}

void taint_lea_r8m8(UINT32 op0, ADDRINT op1, UINT32 op2) {
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & ((TODO: lea_op));
}

void taint_cmp_r8r8(UINT32 op0, UINT32 op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[1])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[2])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[3])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[4])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[5])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0xffffffffffffffff);
	UINT64 tmp1 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp1)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp1)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[6])) | *((uint8_t*)&(((char*)&vcpu.regs[op1])[7])))*0x800);
}

void taint_setne_r1(UINT32 op0, UINT32 op1, UINT32 op2) {
	*((uint8_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xff & (vcpu.regs[op1]);
}

void taint_xor_r4i4(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[3])))*0x80);
}

void taint_xor_r8m8(UINT32 op0, ADDRINT op1, UINT32 op2, UINT32 op3) {
	vcpu.regs[op2]        = 0x4 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[0])))*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[7])) | *((uint8_t*)&(((char*)&taintmap[op1])[7])))*0x80);
	*((uint64_t*)&(((char*)&vcpu.regs[op0])[0]))        = 0xffffffffffffffff & (*((uint64_t*)&(((char*)&taintmap[op1])[0])));
}

void taint_cmp_r1i1(UINT32 op0, void* op1, UINT32 op2, UINT32 op3) {
	UINT64 tmp0 = 0xffffffffffffffff & (!!(*((uint8_t*)&(((char*)&vcpu.regs[op0])[0])))*0xffffffffffffffff);
	vcpu.regs[op2]        = 0x1 & (!!(tmp0)*0x1);
	vcpu.regs[op2]        = 0x10 & (!!(tmp0)*0x10);
	vcpu.regs[op2]        = 0x4 & (!!(tmp0)*0x4);
	vcpu.regs[op2]        = 0x40 & (!!(tmp0)*0x40);
	vcpu.regs[op2]        = 0x80 & (!!(tmp0)*0x80);
	vcpu.regs[op2]        = 0x800 & (!!(tmp0)*0x800);
}

void
ins_inspect(INS ins)
{
	std::string disasm = INS_Disassemble(ins);

	if(0) {}

	else if((disasm.rfind("add ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_add_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mul ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mul_r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RAX,
				IARG_UINT32, LEVEL_BASE::REG::REG_RDX,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("add ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_add_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmovne ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertPredicatedCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmovne_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("jmp ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_jmp_r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r4m4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("lea ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_lea_r8m8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1, IARG_END);

	else if((disasm.rfind("movsxd ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_movsxd_r8r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r4m4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mul ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mul_r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RAX,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("setne ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_setne_m1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_r4m4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_m1i1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m4i4, 
				IARG_MEMORYOP_EA, 0, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m4i4, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m8i8, 
				IARG_MEMORYOP_EA, 0, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_r1r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r8m8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("sar ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_sar_r8i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shr ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shr_r4r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("sar ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_sar_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("sub ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_sub_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m4r4, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1), IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m1i1, 
				IARG_MEMORYOP_EA, 0, IARG_END);

	else if((disasm.rfind("pop ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_pop_r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RSP,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP,
				IARG_UINT32, LEVEL_BASE::REG::REG_[STACK], IARG_END);

	else if((disasm.rfind("sub ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_sub_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("and ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_and_r1r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("neg ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_neg_r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("test ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_test_m1i1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shr ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shr_r4i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shr ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 16)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shr_r2i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("test ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_test_m1r1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("or ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_or_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("and ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_and_m4i4, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shr ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shr_r8i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shl ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shl_r4r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("call ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_call_r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RSP,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP,
				IARG_UINT32, LEVEL_BASE::REG::REG_[STACK], IARG_END);

	else if((disasm.rfind("cmove ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertPredicatedCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmove_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmove ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertPredicatedCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmove_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m8r8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("lea ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_lea_r4m4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m1r1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m8i8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("seta ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_seta_r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_m1r1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("setb ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_setb_r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("movzx ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 16))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_movzx_r4m2, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 16)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 16))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m2r2, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("sete ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_sete_r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shl ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shl_r8i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("add ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_add_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m1r1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1), IARG_END);

	else if((disasm.rfind("movabs ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_movabs_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("movsx ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_movsx_r4r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("add ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_add_r1r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shr ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shr_r1i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shl ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shl_r4i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shl ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shl_r8r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("sub ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_sub_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("test ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_test_m4i4, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("test ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_test_r1r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_m4i4, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("test ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_test_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("and ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_and_r1m1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("test ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_test_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("xor ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_xor_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m1i1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("repe cmpsb ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertPredicatedCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_repe_cmpsb_m1m1, 
				IARG_MEMORYOP_EA, 0,
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RCX,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_m8i8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_m8r8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("bt ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_bt_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m8r8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1), IARG_END);

	else if((disasm.rfind("movzx ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_movzx_r4m1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("rep stosq ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_rep_stosq_m8r8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RCX,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("sbb ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_sbb_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("test ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_test_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("add ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_add_r8m8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("push ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_push_m8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_RSP,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP,
				IARG_UINT32, LEVEL_BASE::REG::REG_[STACK], IARG_END);

	else if((disasm.rfind("and ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_and_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("bt ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_bt_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("or ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_or_r4m4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("push ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_push_r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RSP,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP,
				IARG_UINT32, LEVEL_BASE::REG::REG_[STACK], IARG_END);

	else if((disasm.rfind("div ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_div_r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_RAX,
				IARG_UINT32, LEVEL_BASE::REG::REG_RDX,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("push ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_push_m8, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_RSP,
				IARG_UINT32, LEVEL_BASE::REG::REG_[STACK], IARG_END);

	else if((disasm.rfind("movzx ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_movzx_r4r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_r8m8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("add ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_add_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmovne ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertPredicatedCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmovne_r4r4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_m4r4, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("mov ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_mov_r8m8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1, IARG_END);

	else if((disasm.rfind("movaps ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 48)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 48))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_movaps_m6r6, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("shr ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_shr_r8i8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("and ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_and_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsMemory(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_m1i1, 
				IARG_MEMORYOP_EA, 0,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS, IARG_END);

	else if((disasm.rfind("imul ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_imul_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("lea ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_lea_r8m8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsReg(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_r8r8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, INS_OperandReg(ins, 1),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("setne ", 0) == 0) && (INS_OperandCount(ins) == 1) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_setne_r1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("xor ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 32)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 32))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_xor_r4i4, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("xor ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 64)
			&& INS_OperandIsMemory(ins, 1) && (INS_OperandWidth(ins, 1) == 64))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_xor_r8m8, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_MEMORYOP_EA, 1,
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else if((disasm.rfind("cmp ", 0) == 0) && (INS_OperandCount(ins) == 2) 
			&& INS_OperandIsReg(ins, 0) && (INS_OperandWidth(ins, 0) == 8)
			&& INS_OperandIsImplicit(ins, 1) && (INS_OperandWidth(ins, 1) == 8))
		INS_InsertCall(ins, IPOINT_BEFORE, (AFUNPTR)taint_cmp_r1i1, 
				IARG_UINT32, INS_OperandReg(ins, 0),
				IARG_UINT32, LEVEL_BASE::REG::REG_EFLAGS,
				IARG_UINT32, LEVEL_BASE::REG::REG_RIP, IARG_END);

	else fprintf(stderr, "Warning: Not instrumenting unknown instruction %s", disasm.c_str());
}
