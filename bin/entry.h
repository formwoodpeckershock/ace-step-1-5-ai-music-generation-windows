#ifndef PL_ENTRY_H_C75BFED4
#define PL_ENTRY_H_C75BFED4

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "ace-step-2026-6d680447"
#define PL_VER "1.5"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
