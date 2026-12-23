#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long v2di __attribute__((mode(V2DI)));

/* matching device: pceqb against $zero (the builtin loads zero into a register first) */
static inline v4si ZeroBytes(v4si v)
{
    v4si r;
    __asm__("pceqb %0,%1,$0" : "=r"(r) : "r"(v));
    return r;
}

static inline u8 Differs(v4si value, v4si name)
{
    v4si mask = ZeroBytes(ZeroBytes(name));
    value = (v4si)__builtin_mips5900_pand((v2di)value, (v2di)mask);
    v4si eq = __builtin_mips5900_pceqw(value, name);
    s32 r;
    /* matching device: pceqw result reduction */
    __asm__("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r ^ 1;
}

struct Name { v4si q0, q1; };

struct Rec_00462428 {
    v4si name;
    v4si pad10;
    v4si value;
};

struct Obj_00462428 {
    s32 pad0;
    char label[0x10];
    u8 list14[0xC];
    u8 list20[0xC];
};

extern "C" {
void Octaword_fromText(Name *, const char *) throw();
void func_00462E90(void *, Rec_00462428 *) throw();
void func_00462EF0(void *, const v4si &) throw();
}

extern "C" void func_00462428(Obj_00462428 *self, Rec_00462428 *rec)
{
    v4si v = rec->name;
    Name n;
    Octaword_fromText(&n, self->label);
    if (!Differs(v, n.q0)) {
        func_00462E90(self->list14, rec);
        v4si value = rec->value;
        func_00462EF0(self->list20, value);
    }
}
