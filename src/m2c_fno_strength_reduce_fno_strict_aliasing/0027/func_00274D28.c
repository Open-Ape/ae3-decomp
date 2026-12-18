#include "common.h"
#include "m2c_macros.h"

typedef struct Obj Obj;
struct Obj {
    void *vt;
    s32 head;
};

extern void func_005194A8(Obj *, s32);
extern char D_006AF670[], D_006AF680[];
extern s8 D_0072C6A8;
extern Obj D_0072D488;

/* matching device: -fno-strength-reduce keeps the scaled index in each loop. */
/* matching device: -fno-strict-aliasing preserves guard and head store order. */
/* matching device: materialize subsequent group addresses in t7, then use t5
 * as the base of each indexed loop. */
#define CLEAR_GROUP(owner, offset) do {                                      \
    s32 i;                                                                   \
    register s32 *base asm("t5");                                            \
    if ((offset) == 0x18) {                                                  \
        base = (s32 *)((owner) + (offset));                                  \
    } else {                                                                 \
        /* matching device: form each later address before the store. */     \
        register s32 *start asm("t7") = (s32 *)((owner) + (offset));         \
        __asm__("" : : "r"(start));                                          \
        base = start;                                                        \
    }                                                                        \
    M2C_FIELD((owner), s32 *, offset) = 0;                                   \
    /* matching device: retain t5 across the header store. */                \
    __asm__("" : "+r"(base));                                                \
    for (i = 0; i < 4; ++i)                                                  \
        M2C_FIELD((u32)base + (i << 2), s32 *, 4) = 0;                       \
} while (0)

void func_00274D28(u8 *self, s32 value)
{
    M2C_FIELD(self, s32 *, 8) = value;
    M2C_FIELD(self, s32 *, 0) = 0;
    M2C_FIELD(self, void **, 0xC) = D_006AF680;
    M2C_FIELD(self, s32 *, 4) = 0;
    M2C_FIELD(self, s32 *, 0x10) = 0;
    self[0x14] = 0;
    CLEAR_GROUP(self, 0x18);
    CLEAR_GROUP(self, 0x2C);
    CLEAR_GROUP(self, 0x40);

    if (!D_0072C6A8) {
        Obj *list = &D_0072D488;
        list->vt = D_006AF670;
        D_0072C6A8 = 1;
        list->head = 0;
    }
    func_005194A8(&D_0072D488, (s32)self);
}
