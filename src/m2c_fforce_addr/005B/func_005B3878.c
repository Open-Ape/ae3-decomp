/* matching device: -fforce-addr preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_004A04B4(void *, void *);
void func_004A04D8(void *);
void func_005B3744(void *, void *, s32);
void _ZdlPv(void *);
extern char D_006B3DF0[];

void func_005B3878(void *arg0) {
    typedef struct { s32 a, b, c, d; } Cursor;
    Cursor first, last, begin, end;

    M2C_FIELD(arg0, void **, 0) = D_006B3DF0;
    u8 *member = (u8 *)arg0 + 0x10;
    Cursor *src = (Cursor *)((u8 *)arg0 + 0x18);
    first.a = src->a;
    first.b = src->b;
    first.c = src->c;
    first.d = src->d;
    func_004A04B4(&last, (u8 *)arg0 + 0x28);
    func_004A04B4(&begin, &first);
    func_004A04B4(&end, &last);
    func_005B3744(&begin, &end, 0);
    func_004A04D8(member);
    _ZdlPv(arg0);
}
