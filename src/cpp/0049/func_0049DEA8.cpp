#include "common.h"

struct Vec4 { u128 q; };
struct Block { Vec4 rows[18]; };
struct Flags { u8 a, b, c, d, e; };
struct Word { s32 value; };
struct Tail { s8 v[3]; };

/* Memberwise copy of a large actor state. The field sizes come from the copies; the meanings are unknown. */
struct State {
    void *table;
    Vec4 a, b;
    Block block;
    Vec4 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11;
    Word w[66];
    Flags flags;
    Tail tail;
    f32 x;
    s32 y;
};

/* matching device: the words are members of array elements, so each load waits for the store before it. */
#define COPY(member) self->member = other->member

extern "C" State *func_0049DEA8(State *self, const State *other)
{
    COPY(a);
    COPY(b);
    COPY(block);
    COPY(v0); COPY(v1); COPY(v2); COPY(v3); COPY(v4); COPY(v5);
    COPY(v6); COPY(v7); COPY(v8); COPY(v9); COPY(v10); COPY(v11);
    COPY(w[0].value); COPY(w[1].value); COPY(w[2].value); COPY(w[3].value);
    COPY(w[4].value); COPY(w[5].value); COPY(w[6].value); COPY(w[7].value);
    COPY(w[8].value); COPY(w[9].value); COPY(w[10].value); COPY(w[11].value);
    COPY(w[12].value); COPY(w[13].value); COPY(w[14].value); COPY(w[15].value);
    COPY(w[16].value); COPY(w[17].value); COPY(w[18].value); COPY(w[19].value);
    COPY(w[20].value); COPY(w[21].value); COPY(w[22].value); COPY(w[23].value);
    COPY(w[24].value); COPY(w[25].value); COPY(w[26].value); COPY(w[27].value);
    COPY(w[28].value); COPY(w[29].value); COPY(w[30].value); COPY(w[31].value);
    COPY(w[32].value); COPY(w[33].value); COPY(w[34].value); COPY(w[35].value);
    COPY(w[36].value); COPY(w[37].value); COPY(w[38].value); COPY(w[39].value);
    COPY(w[40].value); COPY(w[41].value); COPY(w[42].value); COPY(w[43].value);
    COPY(w[44].value); COPY(w[45].value); COPY(w[46].value); COPY(w[47].value);
    COPY(w[48].value); COPY(w[49].value); COPY(w[50].value); COPY(w[51].value);
    COPY(w[52].value); COPY(w[53].value); COPY(w[54].value); COPY(w[55].value);
    COPY(w[56].value); COPY(w[57].value); COPY(w[58].value); COPY(w[59].value);
    COPY(w[60].value); COPY(w[61].value); COPY(w[62].value); COPY(w[63].value);
    COPY(w[64].value); COPY(w[65].value);
    /* matching device: the three tail bytes are copied before the flags, and y before x. */
    COPY(tail);
    COPY(flags.a);
    COPY(flags.b);
    COPY(flags.c);
    COPY(flags.d);
    /* matching device: keep the last flag out of the register the first one used. */
    register s32 last asm("$11") = other->flags.e;
    self->flags.e = last;
    COPY(y);
    COPY(x);
    return self;
}
