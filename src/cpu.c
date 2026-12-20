#include "types.h"
#include "cpu.h"
#include "logging.h"

uint32_t regg(BoardData *board, uint8_t idx) {
	if (idx < BOARD_REG_COUNT) {
		return REG(board, idx);
	}
	lf("Invalid register read, idx: %02x\n", idx);
	board->err_code = ERR_IREG_ACC;
	return 0;
}

void regs(BoardData *board, uint8_t idx, uint32_t value) {
	if (idx < BOARD_REG_COUNT) {
		REG(board, idx) = value;
		return;
	}
	board->err_code = ERR_IREG_ACC;
	lf("Invalid register write, idx: %02x, value: %08x\n", idx, value);
}

uint8_t read_ram_safe(BoardData *board, uint32_t segment, uint32_t offset) {
	uint64_t full_addr = (segment << 4) + offset;
	
	//printf("%lu, %ld\n", full_addr, board->ram_size);
	if (full_addr < board->ram_size) {
		return board->ram[full_addr];
	}
	
	board->err_code = ERR_IRAM_ACC;
	lf("Invalid RAM read on %08x:%08x (%010x)\n", segment, offset, full_addr);
	return 0;
}

void write_ram_safe(BoardData *board, uint32_t segment, uint32_t offset, uint8_t value) {
	uint64_t full_addr = (segment << 4) + offset;
	
	if (full_addr < board->ram_size) {
		board->ram[full_addr] = value;
		return;
	}
	
	board->err_code = ERR_IRAM_ACC;
	lf("Invalid RAM write on %08x:%08x (%010x)\n", segment, offset, full_addr);
}

uint8_t read_ram_code(BoardData *board, uint32_t offset) {
	return read_ram_safe(board, RCS(board), offset);
}

void cpu_nop(BoardData *board) {
	RPC(board)++;
}

void cpu_ldi(BoardData *board) {
	/// ldi <reg:1> <value:2>
	
	uint8_t reg = read_ram_code(board, RPC(board) + 1);
	uint8_t value =
		read_ram_code(board, RPC(board) + 2) |
		(read_ram_code(board, RPC(board) + 3) << 8);
	
	regs(board, reg, value);
	
	RPC(board) += 4;
}

void cpu_mov(BoardData *board) {
	uint8_t src = read_ram_code(board, RPC(board) + 1);
	uint8_t dest = read_ram_code(board, RPC(board) + 2);
	
	regs(board, dest, regg(board, src));
	
	RPC(board) += 3;
}

#define ALU_OP(op_name, expr) \
	void cpu_##op_name(BoardData *board) { \
		uint32_t a = regg(board, read_ram_code(board, RPC(board) + 1)); \
		uint32_t b = regg(board, read_ram_code(board, RPC(board) + 2)); \
		uint8_t r = read_ram_code(board, 3); \
		regs(board, r, (uint32_t)(expr)); \
	}

#define FALU_OP(op_name, expr) \
	void cpu_##op_name(BoardData *board) { \
		float32_t a = u32_to_f32(regg(board, read_ram_code(board, RPC(board) + 1))); \
		float32_t b = u32_to_f32(regg(board, read_ram_code(board, RPC(board) + 2))); \
		uint8_t r = read_ram_code(board, 3); \
		regs(board, r, f32_to_u32(expr)); \
	}

ALU_OP(add, a + b)
ALU_OP(sub, a - b)

ALU_OP(mul, a * b)
ALU_OP(smul, (int32_t)a * (int32_t)b)
ALU_OP(div, b == 0 ? 0u : (a / b))
ALU_OP(sdiv, (int32_t)b == 0 ? 0 : ((int32_t)a / (int32_t)b))

FALU_OP(fadd, a + b)
FALU_OP(fsub, a - b)
FALU_OP(fmul, a * b)
FALU_OP(fdiv, a / b)

ALU_OP(and, a & b)
ALU_OP(nand, ~(a & b))
ALU_OP(or, a | b)
ALU_OP(nor, ~(a | b))
ALU_OP(xor, a ^ b)

ALU_OP(shl, a << b)
ALU_OP(shr, a >> b)

void (*insts[256])(BoardData*) = {
	[0x00] = &cpu_nop,
	[0x01] = &cpu_ldi,
	[0x02] = &cpu_mov,
};

#define PRINT_UINT_REPR_HEADER printf("%10s | %8s", "DEC", "HEX")
#define PRINT_UINT_REPR(u) printf("%010d | %08x", u, u)

void dump_regs(BoardData *board) {
	int rpl = 4;
	for (int j = 0; j < rpl; j++) {
		printf("| ID | ");
		PRINT_UINT_REPR_HEADER;
		printf(" ");
	}
	printf("|\n");
	
	for (int i = 0; i < BOARD_REG_COUNT; i++) {
		uint32_t r = REG(board, i);
		printf("| %02x | ", i);
		PRINT_UINT_REPR(r);
		printf(" |\n");
	}
}

int run_inst(BoardData *board) {
	uint8_t opcode = read_ram_code(board, RPC(board));
	
	if (board->err_code) {
		return board->err_code;
	}
	
	printf("%08x:%08x - %02x\n", RCS(board), RPC(board), opcode);
	void (*inst)(BoardData*) = insts[opcode];
	if (inst == NULL) {
		return -1;
	}
	
	inst(board);
	if (board->err_code) {
		return board->err_code;
	}
	
	return 0;
}
