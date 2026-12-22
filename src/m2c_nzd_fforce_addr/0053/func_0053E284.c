/* matching device: -fforce-addr for table accesses and unchecked retail division. */
#include "common.h"
#include "m2c_macros.h"
s32 func_00235824(s32);
s32 func_002358C4(s32, s32);
s32 func_0025C8D0();
s32 func_0025C9E0();
typedef struct { s128 a, b; } Name;
s32 *func_002716BC(void);
Name *func_003714A0(Name *, s32 *, void *);
void func_0038D9CC();
void func_0038DAC8();
void func_0038DBF8(s32, f32, u8);
void func_0038F5D4(s32, s32, f32);
s32 strcmp(const char *, const char *);
extern char D_006F7B00;
extern char D_006F7B08;
extern Name D_006F8490;
extern s32 D_0073FF28;
extern s32 D_0073FF2C;
extern u8 D_0073FF50[];
extern u8 D_00740610[];

void func_0053E284(void *arg0) {
    Name copy, result, key;
    /* matching device: pin the three name lookup arguments. */
    register s32 *table asm("a1");
    register Name *keyPtr asm("a2");
    register Name *resultPtr asm("a0");
    s32 seconds;
    s32 minutes;
    s32 isSpecial;
    s32 stageCheck;
    s32 count;
    s32 time;
    s32 rank;
    void *base;

    table = func_002716BC();
    keyPtr = &key;
    resultPtr = &result;
    /* matching device: order the result and key addresses before the name copy. */
    __asm__("" : "+r"(resultPtr), "+r"(keyPtr));
    key = D_006F8490;
    func_003714A0(resultPtr, table, keyPtr);
    copy = result;
    isSpecial = (strcmp((const char *)&copy, &D_006F7B00) == 0) & (D_0073FF28 == 0x1B);
    {
        s32 last = func_0025C8D0(D_00740610, 0) == 0;
        if (isSpecial & last) return;
    }
    stageCheck = D_0073FF28 ^ 0x18;
    {
        s32 first = (stageCheck == 0);
        s32 second = (strcmp((const char *)&copy, &D_006F7B08) == 0);
        if (first & second) return;
    }
#ifndef VERSION_SCPS_15096
    {
        s32 first = (D_0073FF28 == 0x17);
        s32 second = (D_0073FF2C == 0x17);
        if (first & second) return;
    }
    {
        s32 first = (D_0073FF28 == 0x19);
        s32 second = (D_0073FF2C == 0x19);
        if (first & second) return;
    }
#endif
    base = (void *)((u32)D_00740610 - 0x6C0);
    count = func_0025C9E0((D_0073FF28 << 6) + base, 0);
    if (count == func_0025C8D0((D_0073FF28 << 6) + base, 0)) {
        strcmp((const char *)&copy, &D_006F7B00);
        goto block_6;
    }
    if (((strcmp((const char *)&copy, &D_006F7B00) == 0) | (D_0073FF28 != D_0073FF2C)) != 0) {
block_6:
        time = func_00235824((s32)((D_0073FF28 << 6) + D_0073FF50));
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
        func_0038DAC8(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x2C), 0xC);
        if (time == 0) {
            func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0xC), 10.0f);
            func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), 10.0f);
            func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x18), 10.0f);
            func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x20), 10.0f);
            func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x24), 10.0f);
            goto block_8;
        }
        func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0xC), (f32) ((s32) (time % 100) / 10));
        seconds = (s32) (time / 100) % 60;
        func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), (f32) (seconds % 10));
        func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x18), (f32) (seconds / 10));
        minutes = (s32) (time / 6000) % 60;
        func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x20), (f32) (minutes % 10));
        func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x24), (f32) (minutes / 10));
        rank = func_002358C4((s32)((D_0073FF28 << 6) + D_0073FF50), time);
        if (rank < 3) {
            func_0038F5D4(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x28), (f32) rank);
        } else {
block_8:
            func_0038DAC8(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x28), 0xC);
        }
        func_0038DBF8(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, f32 *, 0x5C), 0);
    }
}
