#include "common.h"

void Octaword_fromText(void *name, const char *text);
void *func_002A8F60(void *page, void *name);

// Looks up a page part by its name string.
void *func_002A8FFC(void *page, const char *text) {
    u8 name[0x20];
    Octaword_fromText(name, text);
    return func_002A8F60(page, name);
}
