#pragma once
#include "types.h"

#define REG_PC 0
#define REG_CS 1
#define REG_SP 2
#define REG_SS 3
#define REG_DS 4

#define REG(board, idx) board->regs[idx]
#define RPC(board) REG(board, REG_PC)
#define RCS(board) REG(board, REG_CS)
#define RSP(board) REG(board, REG_SP)
#define RSS(board) REG(board, REG_SS)
#define RDS(board) REG(board, REG_DS)

extern const void (*insts[256])(BoardData*);
