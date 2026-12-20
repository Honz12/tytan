#pragma once
#include <stdint.h>
#include <stdlib.h>

#define BOARD_REG_COUNT 64
#define BOARD_PORT_COUNT 16

#define DEVICE_ID_NONE 0

typedef struct {
	uint32_t device_id;
	
	void *data;
	size_t data_size;
	
	void (*post)(uint8_t);
	uint8_t (*recieve)(void);
} DevicePort;

typedef struct {
	uint32_t regs[BOARD_REG_COUNT];
	
	uint8_t *ram;
	size_t ram_size;
	
	DevicePort ports[BOARD_PORT_COUNT];
} BoardData;

