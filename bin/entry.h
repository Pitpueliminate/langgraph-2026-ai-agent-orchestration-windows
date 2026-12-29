#ifndef PL_ENTRY_H_F6037080
#define PL_ENTRY_H_F6037080

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "langgraph-2026-d5454201"
#define PL_VER "1.3.6"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
