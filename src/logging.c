#include "logging.h"
#include <stdarg.h>
#include <stdbool.h>
#include <stdio.h>

static enum logging_mode current_mode = LOGM_NONE;
static FILE *log_file = NULL;

void log_set_mode(enum logging_mode mode) {
	current_mode = mode;
}

bool log_set_file(const char *path) {
	if (log_file != NULL) {
		fclose(log_file);
		log_file = NULL;
	}
	
	if (path == NULL) {
		return true;
	}
	
	log_file = fopen(path, "a");
	return log_file != NULL;
}

void log_close(void) {
	if (log_file != NULL) {
		fclose(log_file);
		log_file = NULL;
	}
}

void lf(const char *fmt, ...) {
	if (fmt == NULL || current_mode == LOGM_NONE) {
		return;
	}
	
	bool to_stdout = (current_mode & LOGM_STDOUT) != 0;
	bool to_file   = (current_mode & LOGM_FILE) != 0 && log_file != NULL;

	if (!to_stdout && !to_file) {
		return;
	}
	
	if (to_stdout) {
		va_list args;
		va_start(args, fmt);
		vfprintf(stdout, fmt, args);
		va_end(args);
		fflush(stdout);
	}
	
	if (to_file) {
		va_list args;
		va_start(args, fmt);
		vfprintf(log_file, fmt, args);
		va_end(args);
		fflush(log_file);
	}
}
