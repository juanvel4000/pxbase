#ifndef PXBASE_COMMON_H
#define PXBASE_COMMON_H

#include <sys/types.h>

void pxbase_usage_exit(const char *string);
int parse_mode(const char *s, mode_t *out);

#endif /* PXBASE_COMMON_H */
