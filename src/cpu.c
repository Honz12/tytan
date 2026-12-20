#include "types.h"
#include "cpu.h"
#include "logging.h"

uint8_t read_ram_safe(BoardData *board, uint32_t segment, uint32_t offset) {
	uint64_t full_addr = (segment << 4) + offset;
	
	if (full_addr < board->ram_size) {
		return board->ram[full_addr];
	}
	
	lf("Invalid RAM read on %08x:%08x (%010x)\n", segment, offset, full_addr);
	return 0;
}

void write_ram_safe(BoardData *board, uint32_t segment, uint32_t offset, uint8_t value) {
	uint64_t full_addr = (segment << 4) + offset;
	
	if (full_addr < board->ram_size) {
		board->ram[full_addr] = value;
		return;
	}
	
	lf("Invalid RAM write on %08x:%08x (%010x)\n", segment, offset, full_addr);
}

uint8_t read_ram_code(BoardData *board, uint32_t offset) {
	return read_ram_safe(board, RCS(board), offset);
}

void cpu_nop(BoardData *board) {
	RPC(board)++;
}

void cpu_ldi(BoardData *board) {
	
}

const void (*insts[256])(BoardData*) = {
	
};
