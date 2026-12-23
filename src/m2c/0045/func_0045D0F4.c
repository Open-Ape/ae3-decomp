#include "common.h"
#include "m2c_macros.h"
/* The result uses four consecutive 16-byte rows. */
typedef struct { s128 q[4]; } Matrix;
Matrix func_0010771C(void *, s32);
s32 func_00107898(void *, const char *);
int func_0010F894();
int func_0023C194();
s32 func_0023CDB4();
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void func_00441F40();
typedef struct { s32 e[12]; } Entries;
extern Entries D_006BC340;
extern Entries D_006BC430;

void func_0045D0F4(void *self)
{
    /* matching device: align the local storage to a quadword. */
    u8 sp[0x120] __attribute__((aligned(16)));
    s32 key, index, target;
    u32 i;
    void *timer, *matrix, *cursor;
    *(Entries *)sp = D_006BC340;
    *(Entries *)(sp + 0x30) = D_006BC430;
    i = 0;
    cursor = sp;
    func_00441F40(sp + 0x60);
    do {
        /* matching device: retain the loop header scheduling. */
        while (0) {}
        i += 1;
        *(Matrix *)(sp + 0xA0) = func_0010771C(M2C_FIELD(self, void **, 0x150),
            func_00107898(M2C_FIELD(self, void **, 0x150), M2C_FIELD(cursor, const char **, 0)));
        s128 a = *(s128 *)(sp + 0xA0);
        s128 b = *(s128 *)(sp + 0xB0);
        s128 c = *(s128 *)(sp + 0xC0);
        s128 d = *(s128 *)(sp + 0xD0);
        /* matching device: load all four matrix rows before storing the first. */
        __asm__("" : "+r"(a), "+r"(b), "+r"(c), "+r"(d));
        *(s128 *)(sp + 0x60) = a;
        *(s128 *)(sp + 0x70) = b;
        *(s128 *)(sp + 0x80) = c;
        *(s128 *)(sp + 0x90) = d;
        key = M2C_FIELD(cursor, s32 *, 0x30);

        cursor += 4;
        target = M2C_FIELD(func_0010F894(M2C_FIELD(self, s32 *, 0xE0)), s32 *, 0xFC);
        *(Name *)((sp + 0x100)) = Octaword_fromText((const char *)key);
        index = func_0023C194(target, (sp + 0x100), 0);

        matrix = (void *)(func_0023CDB4(target) + (index << 6));
        M2C_FIELD(matrix, s128 *, 0) = M2C_FIELD(sp, s128 *, 0xA0);
        M2C_FIELD(matrix, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0xB0);
        M2C_FIELD(matrix, s128 *, 0x20) = M2C_FIELD(sp, s128 *, 0xC0);
        M2C_FIELD(matrix, s128 *, 0x30) = M2C_FIELD(sp, s128 *, 0xD0);
    } while (i < 0xCU);
    timer = M2C_FIELD(self, void **, 0x150);
    M2C_FIELD(timer, f32 *, 0x24) = (f32) (M2C_FIELD(M2C_FIELD(M2C_FIELD(self, void **, 0x134), void **, 0x124), f32 *, 0x24) - M2C_FIELD(self, f32 *, 0x154));
    if (M2C_FIELD(timer, u8 *, 0x20) != 0) {
        for (;;) {}
    }
}
