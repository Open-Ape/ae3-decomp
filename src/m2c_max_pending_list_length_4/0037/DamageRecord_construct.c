/* matching device: -Os -G0 --param max-pending-list-length=4 for the instruction schedule. */
#include "common.h"
#include "m2c_macros.h"

extern u64 D_006A2F28;
extern s32 D_0064991C;
void *_Znwj(u32);
s32 isSlingshot(s128 *);

/* Keeps a hit, its power and the costume of the player until the struck object works out the damage; marks cowboy
 * slingshot shots and kung fu hits, which count more. */
void DamageRecord_construct(void **out, s128 *key, s32 unused, const s128 *data, f32 scale)
{
    void *obj = _Znwj(0x70);
    s128 z = 0;
    M2C_FIELD(obj, s32 *, 0x30) = 0;
    M2C_FIELD(obj, s128 *, 0x10) = z;
    /* matching device: prepare the call argument between the first two clears. */
    register s128 *check asm("a0") = key;
    M2C_FIELD(obj, s128 *, 0x20) = z;

    /* matching device: increment t6 while preserving a copy of the old counter. */
    register u64 seq asm("t6") = D_006A2F28;
    u64 prev = seq;
    M2C_FIELD(obj, s128 *, 0x40) = z;
    /* matching device: separate the two live counter values. */
    asm("" : "+r"(seq) : "r"(prev));
    D_006A2F28 = seq + 1;
    /* matching device: free t7 for the selector after writing the counter. */
    asm("" : : "m"(D_006A2F28) : "t7");
    M2C_FIELD(obj, u8 *, 0x65) = 0;
    /* matching device: separate the selector load from the flag clear. */
    asm volatile ("" : "+m"(D_0064991C) : "m"(D_006A2F28));
    s32 kind = D_0064991C;
    M2C_FIELD(obj, u64 *, 0x50) = prev;
    *(s32 *)obj = kind;
    *out = obj;

    s128 first = data[0];
    M2C_FIELD(obj, u8 *, 0x64) = 0;
    M2C_FIELD(obj, s128 *, 0x10) = first;
    M2C_FIELD(obj, s128 *, 0x20) = data[1];
    M2C_FIELD(obj, s128 *, 0x30) = data[2];
    M2C_FIELD(obj, s128 *, 0x40) = data[3];
    M2C_FIELD(obj, f32 *, 0x60) = scale;
    M2C_FIELD(obj, s128 *, 0x50) = data[4];
    if (isSlingshot(check)) {
        void *p = *out;
        if (*(s32 *)p == 2)
            M2C_FIELD(p, u8 *, 0x65) = 1;
    } else {
        void *p = *out;
        if (*(s32 *)p == 5)
            M2C_FIELD(p, u8 *, 0x64) = 1;
    }
}
