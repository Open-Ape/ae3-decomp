/* Copies a panel state member by member and returns the destination. */
#include "common.h"

/* Packed values are assigned through a reference, one quadword at a time. */
struct Packed {
    s128 q;
    Packed &operator=(const Packed &o) { q = o.q; return *this; }
};

/* Three members are 64 bits wide in the Japanese version. */
#ifdef VERSION_SCPS_15096
typedef s64 Word;
#else
typedef s32 Word;
#endif

/* The member types follow the loads and stores of the copy. Their meaning is unknown. */
struct State {
    Word field00, field04;
    s32 field08;
    f32 field0C, field10, field14, field18, field1C, field20, field24, field28, field2C, field30;
    Word field34;
    bool flag38;
    u16 field3A;
    f32 field3C, field40, field44, field48, field4C, field50;
    s32 field54, field58;
    Packed packed60, packed70;
    s32 field80;
    bool flag84;
    f32 field88;
    Packed packed90, packedA0;
    f32 fieldB0, fieldB4, fieldB8;
    s32 fieldBC, fieldC0;
    f32 fieldC4;
#ifndef VERSION_SCPS_15096
    f32 fieldC8;
#endif
};

extern "C" State *func_004CA8B0(State *self, const State *other)
{
    self->field00 = other->field00;
    self->field04 = other->field04;
    self->field08 = other->field08;
    self->field0C = other->field0C;
    self->field10 = other->field10;
    self->field14 = other->field14;
    self->field18 = other->field18;
    self->field1C = other->field1C;
    self->field20 = other->field20;
    self->field24 = other->field24;
    self->field28 = other->field28;
    self->field2C = other->field2C;
    self->field30 = other->field30;
    self->field34 = other->field34;
    self->flag38 = other->flag38;
    self->field3A = other->field3A;
    self->field3C = other->field3C;
    self->field40 = other->field40;
    self->field44 = other->field44;
    self->field48 = other->field48;
    self->field4C = other->field4C;
    self->field50 = other->field50;
    self->field54 = other->field54;
    self->field58 = other->field58;
    self->packed60 = other->packed60;
    self->packed70 = other->packed70;
    self->field80 = other->field80;
    self->flag84 = other->flag84;
    self->field88 = other->field88;
    self->packed90 = other->packed90;
    self->packedA0 = other->packedA0;
    self->fieldB0 = other->fieldB0;
    self->fieldB4 = other->fieldB4;
    self->fieldB8 = other->fieldB8;
    self->fieldBC = other->fieldBC;
    self->fieldC0 = other->fieldC0;
    self->fieldC4 = other->fieldC4;
#ifndef VERSION_SCPS_15096
    self->fieldC8 = other->fieldC8;
#endif
    return self;
}
