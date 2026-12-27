#include "common.h"
extern u8 D_0072D418[];
void NameMap_destruct(void *p);

/* Destroys the map that says where the data of each table lies in the archive; runs at the end of the program. */
void configPool_destroyFileMap(void)
{
    NameMap_destruct(D_0072D418);
    /* matching device: keeps the last call before the epilogue (retail makes no tail call here). */
    __asm__("");
}
