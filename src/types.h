#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#define BOARD_REG_COUNT 64
#define BOARD_PORT_COUNT 16

#define DEVICE_ID_NONE 0


typedef float  float32_t;
typedef double float64_t;

_Static_assert(sizeof(float32_t) == 4, "float32_t must be 32 bits");
_Static_assert(sizeof(float64_t) == 8, "float64_t must be 64 bits");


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
	
	int err_code;
} BoardData;

static inline float32_t u32_to_f32(uint32_t bits) {
	float32_t out;
	memcpy(&out, &bits, sizeof(out));
	return out;
}

static inline uint32_t f32_to_u32(float32_t bits) {
	uint32_t out;
	memcpy(&out, &bits, sizeof(out));
	return out;
}

