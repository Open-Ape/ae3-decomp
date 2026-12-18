#include "common.h"
#include "m2c_macros.h"

void func_002616F0(void *, f32);
void func_00264E10(void *, f32);
void func_00264F60(void *, f32);
void func_002650D8(void *, f32);
void func_00512A40(void *, f32);
void func_00512CCC(void *, f32);

extern s32 D_006EC638[4];

void func_00263D20(void *self, f32 time)
{
    void **saved[5];
    void **begin2;
    void **begin3;
    void **begin4;
    /* matching device: reload this cursor in t7 after each call. */
    register void **cursor1 asm("t7");
    /* matching device: reload this cursor in t7 after each call. */
    register void **cursor2 asm("t7");
    /* matching device: reload this cursor in t7 after each call. */
    register void **cursor3 asm("t7");
    /* matching device: reload this cursor in t7 after each call. */
    register void **cursor4 asm("t7");
    void *last;
    s32 pass;
    /* matching device: compare the initial pointer in t6. */
    register void **begin5 asm("t6");
    /* matching device: reload this cursor in t7 after each call. */
    register void **cursor5 asm("t7");
    void *item;

    M2C_FIELD(self, f32 *, 0x60) = time;
    /* matching device: load the first cursor ahead of its end pointer. */
    __asm__("lw %0,%1" : "=r"(cursor1) : "m"(M2C_FIELD(self, void ***, 0x20)));
    saved[0] = cursor1;
    if (cursor1 != M2C_FIELD(self, void ***, 0x24)) {
        do {
            func_002616F0(*cursor1, time);
            cursor1 = saved[0] + 1;
            saved[0] = cursor1;
        } while (cursor1 != M2C_FIELD(self, void ***, 0x24));
    }

    begin2 = M2C_FIELD(self, void ***, 0x68);
    saved[1] = begin2;
    if (begin2 != M2C_FIELD(self, void ***, 0x6C)) {
        cursor2 = begin2;
        /* matching device: keep the cursor move ahead of the saved registers. */
        __asm__("" : "+r"(cursor2));
        do {
            func_00512A40(*cursor2, time);
            cursor2 = saved[1] + 1;
            saved[1] = cursor2;
        } while (cursor2 != M2C_FIELD(self, void ***, 0x6C));
    }

    begin3 = M2C_FIELD(self, void ***, 0x74);
    saved[2] = begin3;
    if (begin3 != M2C_FIELD(self, void ***, 0x78)) {
        cursor3 = begin3;
        /* matching device: keep the cursor move ahead of the saved registers. */
        __asm__("" : "+r"(cursor3));
        do {
            func_002650D8(*cursor3, time);
            cursor3 = saved[2] + 1;
            saved[2] = cursor3;
        } while (cursor3 != M2C_FIELD(self, void ***, 0x78));
    }

    begin4 = M2C_FIELD(self, void ***, 0x80);
    saved[3] = begin4;
    if (begin4 != M2C_FIELD(self, void ***, 0x84)) {
        cursor4 = begin4;
        /* matching device: keep the cursor move ahead of the saved registers. */
        __asm__("" : "+r"(cursor4));
        do {
            func_00512CCC(*cursor4, time);
            cursor4 = saved[3] + 1;
            saved[3] = cursor4;
        } while (cursor4 != M2C_FIELD(self, void ***, 0x84));
    }

    pass = 0;
    do {
        begin5 = M2C_FIELD(self, void ***, 0x98);
        saved[4] = begin5;
        if (begin5 != M2C_FIELD(self, void ***, 0x9C)) {
            cursor5 = begin5;
            /* matching device: keep the cursor move ahead of the saved registers. */
            __asm__("" : "+r"(cursor5));
            do {
                item = *cursor5;
                if (D_006EC638[pass] == M2C_FIELD(item, s32 *, 0x58)) {
                    func_00264E10(item, time);
                }
                cursor5 = saved[4] + 1;
                saved[4] = cursor5;
            } while (cursor5 != M2C_FIELD(self, void ***, 0x9C));
        }
        pass += 1;
    } while (pass < 4);

    last = M2C_FIELD(self, void **, 0xA4);
    if (last != 0) {
        func_00264F60(last, time);
    }
}
