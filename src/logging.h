#pragma once
#include <stdio.h>
#include <stdbool.h>

enum logging_mode {
	LOGM_NONE = 0,
	LOGM_STDOUT = 1,
	LOGM_FILE = 2,
	LOGM_STDOUT_FILE = 3
};

void log_set_mode(enum logging_mode mode);
bool log_set_file(const char *path);
void log_close(void);
void lf(const char *fmt, ...);

