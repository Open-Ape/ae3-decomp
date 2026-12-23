#include "common.h"

typedef struct { u8 pad[12]; int count; u8 gap[8]; char *items; } List;
void *EntityHandle_assign(void *, void *);
int func_0020B468(char *);
int EntityHandle_isValid(void *);

void func_0035706C(List *list)
{
    int i = 0;
    if (list->count > 0) {
        do {
            int offset = i * 8;
            ++i;
            if (EntityHandle_isValid(list->items + offset)) {
                u32 value = *(u32 *)(func_0020B468(list->items + offset) + 0x4C);
                /* matching device: retain the unsigned byte test on the comparison */
                void *nil = 0;
                unsigned small = value < 2;
                asm volatile("" : "+r"(small));
                if (!(u8)small) {
                    EntityHandle_assign(list->items + offset, nil);
                }
            }
        } while (i < list->count);
    }
}
