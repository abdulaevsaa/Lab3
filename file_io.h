#pragma once

#include "deque.h"

int save_deque(const char *filename, Deque *dq, const char *mode);
int load_file(const char *filename, char *orig, int orig_sz, char *sorted, int sorted_sz);
int parse_numbers(const char *line, Deque *dq);