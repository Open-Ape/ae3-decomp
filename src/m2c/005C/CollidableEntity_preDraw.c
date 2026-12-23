#include "common.h"
#include "m2c_macros.h"

s32 func_002460A0(s32 *, void *);
s32 func_00267F8C(void *, void *);
void *func_002689F8(void *);
s32 *func_00268A50(void *);
int func_00285C44(void *, s32, s32, s32);
void func_00285C7C(void *, s32);
void func_00372F60(void *);
void *func_0037A1CC(void *);
s32 isDebugDisplayOn(void);
s32 MessagePipe_takeText(void *, const char *);
extern const char D_00717488[];
extern const char D_00717498[];
extern const char D_007174A0[];
extern const char D_007174A8[];

typedef int v4si __attribute__((vector_size(16)));

static inline s32 IsZero(s128 a)
{
    v4si q = __builtin_mips5900_pceqw((v4si)a, (v4si)(s128)0);
    s32 r;
    /* matching device: reduce the four lane comparison. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(q));
    return r;
}

/* Event fields inferred from the four consecutive name tests. */
void CollidableEntity_preDraw(void *self)
{
    s32 isEmpty;
    void *events;

    M2C_FIELD(self, s128 *, 0x30) = (s128) M2C_FIELD(self, s128 *, 0x1B0);
    func_00372F60((u8 *)self + 0x1B0);
    if (M2C_FIELD(self, s32 *, 0x260) > 0) {
        if (M2C_FIELD(self, void **, 0x1A0) != NULL) {
            /* matching device: preserve both stack stores of the empty name. */
            s128 empty[2];
            empty[0] = 0;
            empty[1] = 0;
            isEmpty = IsZero(M2C_FIELD(self, s128 *, 0xF0)) && IsZero(M2C_FIELD(self, s128 *, 0x100));

            if ((isEmpty ^ 1) != 0) {
                func_00267F8C(M2C_FIELD(self, void **, 0x1A0), func_0037A1CC((u8 *)self + 0x60));

                if (M2C_FIELD(self, u8 *, 0x26C) != 0) {
                    func_00285C44(func_002689F8(M2C_FIELD(self, void **, 0x1A0)), (s32)self, -1, 0);
                    func_002460A0(func_00268A50(M2C_FIELD(self, void **, 0x1A0)), self);

                    if (isDebugDisplayOn() != 0) {
                        func_00285C7C(func_002689F8(M2C_FIELD(self, void **, 0x1A0)), -1);
                    }
                }
            }
        }
        events = (u8 *)self + 0x264;
        if (MessagePipe_takeText(events, D_00717488)) {
            M2C_FIELD(M2C_FIELD(self, void **, 0x1A0), _Bool *, 0x30) = 0;
        } else if (MessagePipe_takeText(events, D_00717498)) {
            M2C_FIELD(M2C_FIELD(self, void **, 0x1A0), _Bool *, 0x30) = 1;
        } else if (MessagePipe_takeText(events, D_007174A0)) {
            M2C_FIELD(self, _Bool *, 0x26C) = 0;
        } else if (MessagePipe_takeText(events, D_007174A8)) {
            M2C_FIELD(self, _Bool *, 0x26C) = 1;
        }
    }
}
