#include "common.h"
#include "m2c_macros.h"
typedef struct String String;
typedef struct { void *node; } Iterator;

/* The C++ iterator result occupies the first argument on the EE. */
Iterator *func_005B6C00(void *, void *, const void *);
Iterator *func_005B6D38(void *, void *, void *, const void *);
void func_0035B9D4(void *, const char *);
void **func_005B6CB8(void **, void *, void *);
void func_005B70AC(u8 *, s32, s32);
void func_005B7194(s32 *);
void func_005B71D4(void *, s32);
u8 **func_005B71DC(void *, void *);
void func_005B72A8(s32 *, void *);
void func_00626FB0(void *, const void *);
String *func_00627718(void *, const void *);
s32 func_00627E60(const void *, const void *);
s32 memcmp(const void *, const void *, u32);
extern void *D_00697D4C;
extern _Bool D_0072BFB4;
extern s32 D_00744D28;
extern void *D_00744D58;

/* matching device: disable jump threading to keep the two iterator tests separate. */
void func_003643F0(void **key) {
    u8 sp[0xB0] __attribute__((aligned(16)));
    s32 insert;
    s32 order;
    u32 length;
    u32 oldLength;
    void *data;
    void *entry;
    void *name;

    data = *key;
    {
        /* matching device: stage the value before releasing t7. */
        register u32 staged asm("t7") = M2C_FIELD(D_00744D58, u32 *, -0xC);
        __asm__("" : "+r"(staged));
        oldLength = staged;
    }
    length = M2C_FIELD(data, u32 *, -0xC);
    M2C_FIELD(sp, u32 *, 0xA0) = length;
    {
        /* matching device: keep the store value in t7 until the address is ready. */
        register u32 value asm("t7") = oldLength;
        M2C_FIELD(sp, u32 *, 0xA4) = value;
    }
    order = memcmp(data, D_00744D58, *(s32 *)((oldLength < length) ? &M2C_FIELD(sp, u32 *, 0xA4) : &M2C_FIELD(sp, u32 *, 0xA0)));
    if (order == 0) {
        order = M2C_FIELD(sp, u32 *, 0xA0) - M2C_FIELD(sp, u32 *, 0xA4);
    }
    if (order != 0) {
        func_005B6C00(sp, &D_00744D28, key);
        M2C_FIELD(sp, s32 *, 0x10) = D_00744D28;
        if (M2C_FIELD(sp, s32 *, 0x0) != D_00744D28) {
            if (M2C_FIELD(D_00744D58, u32 *, -0xC) != 0) {
                func_005B6C00(&M2C_FIELD(sp, s32 *, 0x20), &D_00744D28, &D_00744D58);
                M2C_FIELD(sp, s32 *, 0x30) = D_00744D28;
                if (M2C_FIELD(sp, s32 *, 0x20) != D_00744D28) {
                    /* matching device: prepare the one-byte insert test before the tree lookup. */
                    insert = 0;
                    func_005B6CB8(&M2C_FIELD(sp, void **, 0x40), &D_00744D28, &D_00744D58);
                    func_005B71D4(&M2C_FIELD(sp, s32 *, 0x50), D_00744D28);
                    if ((M2C_FIELD(sp, void **, 0x40) == M2C_FIELD(sp, void **, 0x50)) || ((func_00627E60(&D_00744D58, M2C_FIELD(sp, void **, 0x40) + 0x10) < 0))) {
                        insert = 1;
                    }
                    if ((insert & 255) != 0) {
                        M2C_FIELD(sp, void **, 0x70) = M2C_FIELD(sp, void **, 0x40);
                        func_00626FB0(&M2C_FIELD(sp, s32 *, 0x80), &D_00744D58);
                        M2C_FIELD(sp, s32 *, 0x84) = 0;
                        func_005B72A8(&M2C_FIELD(sp, s32 *, 0x90), &M2C_FIELD(sp, void **, 0x70));
                        func_005B6D38(&M2C_FIELD(sp, void **, 0x60), &D_00744D28, &M2C_FIELD(sp, s32 *, 0x90), &M2C_FIELD(sp, s32 *, 0x80));
                        M2C_FIELD(sp, void **, 0x40) = M2C_FIELD(sp, void **, 0x60);
                        func_005B7194(&M2C_FIELD(sp, s32 *, 0x80));
                    }
                    entry = M2C_FIELD(M2C_FIELD(sp, void **, 0x40), void **, 0x14);
                    name = M2C_FIELD(entry, void **, 0);
                    M2C_FIELD(entry, _Bool *, 0x10) = 0;
                    *(u8 *)(name + M2C_FIELD(name, s32 *, -0xC)) = D_0072BFB4;
                    func_0035B9D4(D_00697D4C, M2C_FIELD(entry, void **, 0));
                }
            }
            func_005B70AC(*func_005B71DC(&D_00744D28, key), 0, 0);
            func_00627718(&D_00744D58, key);
        }
    }
}
