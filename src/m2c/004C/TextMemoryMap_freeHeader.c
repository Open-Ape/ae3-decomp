#include "common.h"
#include "m2c_macros.h"

void TextMemoryMap_freeNode(void *arg1, M2C_UNK);

/* Frees the head node of the map of text memory, after all entries are gone. */
void TextMemoryMap_freeHeader(void **arg0) {
    TextMemoryMap_freeNode(*arg0, 1);
}
