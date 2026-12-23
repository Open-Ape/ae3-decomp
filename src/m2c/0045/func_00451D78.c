#include "common.h"

#include <string.h>

int EntityHandle_isValid(void *);
extern char D_006BA3A8[];
extern char D_006BA3B0[];
extern char D_006BA3B8[];

char *func_00451D78(u8 *self, char *buf) {
    if (!EntityHandle_isValid(self + 8)) return D_006BA3A8;
    strcpy(buf, **(u8 **)(self + 0x10) ? D_006BA3B0 : D_006BA3B8);
    return buf;
}
