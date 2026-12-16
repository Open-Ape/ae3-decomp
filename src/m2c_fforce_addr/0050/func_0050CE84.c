/* matching device: -fforce-addr preserves the instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_0050D1F8(void *, void *);
void func_0050CBB4(void *);
void func_0050D21C(void *, void *, s32);
void func_0036C308(void *);
extern char D_006AF430[];

void func_0050CE84(void *arg0) {
    typedef struct { s32 a, b, c, d; } Cursor;
    Cursor first, last, begin, end;

    M2C_FIELD(arg0, void **, 0) = D_006AF430;
    u8 *member = (u8 *)arg0 + 0xC;
    Cursor *src = (Cursor *)((u8 *)arg0 + 0x14);
    first.a = src->a;
    first.b = src->b;
    first.c = src->c;
    first.d = src->d;
    func_0050D1F8(&last, (u8 *)arg0 + 0x24);
    func_0050D1F8(&begin, &first);
    func_0050D1F8(&end, &last);
    func_0050D21C(&begin, &end, 0);
    func_0050CBB4(member);
    func_0036C308(arg0);
}
