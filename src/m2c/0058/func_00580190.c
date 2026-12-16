#include "common.h"

typedef struct { s32 words[26]; } Record;
extern u8 *D_00697060;
extern s32 D_0069706C;

void func_00580190(void *arg0, u8 *arg1) {
    Record *src;
    if (D_0069706C >= 0) {
        src = (Record *)(D_00697060 + (D_0069706C << 8));
    } else {
        src = NULL;
    }
    if (src != NULL) {
        *(Record *)(arg1 + 0x204) = *src;
    }
}
