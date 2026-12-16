/* matching device: -fno-strict-aliasing keeps both key copies in one stack slot. */
#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

typedef struct { s128 lo, hi; } Name;
extern const Name D_006FD880;
extern const Name D_006FD8A0;
extern const char D_006FD8C0[], D_006FD8C8[], D_006FD8D0[], D_006FD8D8[];
extern const char D_006FD8E0[], D_006FD8E8[], D_006FD8F0[];
s32 *func_002716BC(void);
_Bool func_00288498(s32, s32, s32);
u8 *func_002C204C(s32, s32, s32);
void *func_002C5D4C(void);
u8 *func_002CC128(s32);
u8 *func_002CC630(s32);
u8 *func_002CF078(s32, const s128 *, s32);
u8 *func_002D2B88(s32, s32);
Name *func_003714A0(Name *, s32 *, void *);
int strcmp(const char *, const char *);

void func_0054F438(void *p)
{
    Name value;
    Name key;
    s32 id = 7;
    s32 *owner;
    int empty;

    M2C_FIELD(p, s32 *, 0) = 0;
    func_00288498(0x21, 8, 0x40);
    func_00288498(0x1B, 0x20, 0x40);
    M2C_FIELD(p, void **, 8) = func_002C5D4C();
    owner = func_002716BC();
    key = D_006FD880;
    func_003714A0(&value, owner, &key);
    empty = 0;
    if (EQ128_ZERO(value.lo))
        empty = EQ128_ZERO(value.hi) != 0;
    if (!(empty & 0xFF) && strcmp((char *)&value, D_006FD8C0)) {
        if (!strcmp((char *)&value, D_006FD8C8) || !strcmp((char *)&value, D_006FD8D0))
            id = 11;
        else if (!strcmp((char *)&value, D_006FD8D8) || !strcmp((char *)&value, D_006FD8E0))
            id = 14;
        else if (!strcmp((char *)&value, D_006FD8E8) || (id = 18, !strcmp((char *)&value, D_006FD8F0)))
            id = 17;
    }
    M2C_FIELD(p, u8 **, 0xC) = func_002CC630(M2C_FIELD(p, s32 *, 8));
    M2C_FIELD(p, u8 **, 0x10) = func_002CC128(M2C_FIELD(p, s32 *, 8));
    M2C_FIELD(p, u8 **, 0x18) = func_002C204C(M2C_FIELD(p, s32 *, 8), 2, id);
    key = D_006FD8A0;
    M2C_FIELD(p, u8 **, 0x14) = func_002CF078(M2C_FIELD(p, s32 *, 8), &key.lo, 2);
    M2C_FIELD(p, u8 **, 0x1C) = func_002D2B88(M2C_FIELD(p, s32 *, 8), 1);
}
