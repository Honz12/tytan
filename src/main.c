#include <string.h>
#include <stdlib.h>
#include "types.h"
#include "logging.h"
#include "cpu.h"

#define TYTAN_VERSION "0.1.0"

void reset_board(BoardData *board) {
	/// Resets everything about the board, except for RAM parameters
	
	for (int i = 0; i < BOARD_REG_COUNT; i++) {
		board->regs[i] = 0;
	}
	
	for (int i = 0; i < BOARD_PORT_COUNT; i++) {
		board->ports[i].device_id = DEVICE_ID_NONE;
		
		board->ports[i].post = NULL;
		board->ports[i].recieve = NULL;
		
		board->ports[i].data = NULL;
		board->ports[i].data_size = 0;
	}

	board->err_code = 0;
}

uint64_t size_str_to_uint64(char *str) {
	/// converts a decimal string representation to a uint64_t
	/// allows for syntax such as "10K" for `10 << 10`
	/// 'K' -> `<< 10`
	/// 'M' -> `<< 20`
	/// 'G' -> `<< 30`
	/// such syntax MUST end the number (expects '\0' after)
	/// invalid input will result to 0
	
	uint64_t output = 0;
	
	while (*str) {
		if ('0' <= *str && *str <= '9') {
			output = output * 10 + *str - '0';
		}
		else if (*str == 'K') {
			output <<= 10;
			str++;
			if (*str != 0) {
				return 0; // expected null string terminator
			}
			break;
		}
		else if (*str == 'M') {
			output <<= 20;
			str++;
			if (*str != 0) {
				return 0; // expected null string terminator
			}
			break;
		}
		else if (*str == 'G') {
			output <<= 30;
			str++;
			if (*str != 0) {
				return 0; // expected null string terminator
			}
			break;
		}
		else {
			return 0; // invalid character
		}
		str++;
	}
	return output;
}

int run(BoardData *board, int mipt) {
	bool running = true;
	
	while (running) {
		for (int i = 0; i < mipt; i++) {
			int rcode = run_inst(board);
			
			if (rcode) {
				printf("Failed instruction with rcode %d!\n", rcode);
				running = false;
			}
		}
	}
	return 0;
}

int main(int argc, char **argv) {
	uint64_t ram_size = 0;
	
	// FLAGS COLLECTION
	
	enum flagcs {
		FCS_NONE, FCS_RAM
	};
	enum flagcs fcs = FCS_NONE;
	
	for (int i = 1; i < argc; i++) {
		char *arg = argv[i];
		if (fcs == FCS_NONE) {
			if (strcmp(arg, "-ram") == 0) {
				fcs = FCS_RAM;
			}
			else {
				printf("Unknown flag '%s'\n", arg);
				return 1;
			}
		}
		else if (fcs == FCS_RAM) {
			ram_size = size_str_to_uint64(arg);
			fcs = FCS_NONE;
		}
	}
	
	// VERSION PRINT
	
	log_set_mode(LOGM_STDOUT);
	
	lf("TYTAN VER " TYTAN_VERSION "\n");
	
	// BOARD INIT
	
	lf("Initializing board...\n");
	
	BoardData board;
	reset_board(&board);
	
	if (ram_size == 0) {
		lf("Invalid RAM size provided. Exiting.\n");
		return 1;
	}
	
	lf("Allocating %lu bytes of RAM...\n", ram_size);
	
	board.ram_size = ram_size;
	board.ram = malloc(ram_size);
	
	if (board.ram == NULL) {
		lf("Failed to initialize RAM.\n");
		return 2;
	}
	
	lf("Board initialization done.\n");
	
	run(&board, 1);
	dump_regs(&board);
	
	// EXIT
	
	log_close();
}

