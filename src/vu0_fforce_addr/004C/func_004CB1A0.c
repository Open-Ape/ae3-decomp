/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr keep the default vector and field addresses in registers. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct { u8 data[16]; } Alloc;

void _ZdlPv();
s32 func_001E2194();
void func_0038D4FC();
void func_0049C148();
void func_004CB46C();
void func_004CBB5C();
void func_004CC26C();
void func_004CC2DC();
void func_004CC314();
void func_004CC384();
void func_004CC3A4();
void func_004CC3C4();
u32 func_004CC450();
void func_004CC474();
void func_004CC48C();
void func_004CC5A4();
void func_00626C70();
void func_00627FC0();
void *memmove(void *, const void *, u32);
extern M2C_UNK D_006DB8E8;

typedef struct {
    u8 pad000[0x4];
    void *field004;
    void *field008;
    u8 pad00C[0x58];
    s32 field064;
    s32 field068;
    u8 pad06C[0x8];
    s32 field074;
    u8 pad078[0x4];
    s32 field07C;
    s32 field080;
    u8 pad084[0x4];
    s32 field088;
    u8 pad08C[0x4];
    s32 field090;
    u8 pad094[0x4];
    s32 field098;
    u8 pad09C[0x4];
#ifndef VERSION_SCPS_15096
    s32 field0A0; /* a vector that is not in the Japanese version */
    s32 field0A4;
    s32 field0A8;
#endif
    s32 field0AC;
    s32 field0B0;
    s32 field0B4;
    s32 field0B8;
    s32 field0BC;
    u8 pad0C0[0x10];
    s32 field0D0;
    s32 field0D4;
    s32 field0D8;
    f32 field0DC;
#ifndef VERSION_SCPS_15096
    s32 field0E0; /* not in the Japanese version */
#endif
    u8 pad0E4[0xC];
#ifdef VERSION_SCPS_15096
    u8 style[0xE0]; /* three of its members are 64 bits wide here */
#else
    u8 style[0xD0];
#endif
    s32 field1C0;
    s32 field1C4;
    s32 field1C8;
    s32 field1CC;
    s32 field1D0;
    s32 field1D4;
    s32 field1D8;
    u8 pad1DC[0x74];
    s32 field250;
    s32 field254;
    s32 field258;
    u8 pad25C[0x4];
    v4sf position;
    s8 flag;
    u8 pad271[0x1F];
#ifndef VERSION_SCPS_15096
    s32 field290; /* from here on not in the Japanese version */
    s32 field294;
#endif
} State;

/* The three-word ranges are inferred from their begin, end and capacity accesses. */
void func_004CB1A0(State *self)
{
    /* matching device: use the VU0 constant vector for the default transform */
    register v4sf origin asm("vf0");
    Alloc sp;
    s32 initial;
    s32 handleB8;
    s32 handleBC;
    s32 owned;
    s32 lastEntry;
    s32 firstEntry;
    s32 ref8;
    s32 ref4;
    s32 begin;
    void *header8;
    void *header4;

    initial = self->field1D8;
    if (initial != 0) {
        func_0038D4FC(initial);
        owned = self->field1D8;
        if (owned != 0) {
            func_0038D4FC(owned);
            _ZdlPv(owned);
        }
        self->field1D8 = 0;
    }
    func_004CC314(self->field1C0, self->field1C4, 0);
    func_004CC314(self->field1CC, self->field1D0, 0);
    func_004CBB5C(self);
    func_004CB46C(self);
    handleB8 = self->field0B8;
    if (handleB8 != 0) {
        func_001E2194(handleB8, &D_006DB8E8);
        self->field0B8 = 0;
    }
    handleBC = self->field0BC;
    if (handleBC != 0) {
        func_001E2194(handleBC, &D_006DB8E8);
        self->field0BC = 0;
    }
    func_004CC26C(self->field0D0, self->field0D4, 0);
    firstEntry = self->field0D0;
    lastEntry = self->field0D4;
    /* Erasing the entire range leaves a zero-length tail to move. */
    memmove((void *)firstEntry, (void *)lastEntry, 0);
    s32 len = ((lastEntry - firstEntry) >> 2) * 4;
    s32 end = self->field0D4;
    end -= len;
    self->flag = 0;
#ifdef VERSION_SCPS_15096
    /* matching device: the store as an asm instruction stays behind the other stores. */
    asm("sqc2 $vf0,%0" : "=m"(self->position));
    self->field0D4 = end;
#else
    /* matching device: clear the byte before the vector store while updating the end pointer. */
    asm("" : "+r"(end) : "m"(self->flag));
    self->position = origin;
    self->field0D4 = end;
    func_004CC48C(&self->field294);
    func_004CC474(&self->field294);
#endif
    func_004CC5A4(self->field250, self->field254, 0);
    begin = self->field250;
    func_004CC3C4(begin, (s32) (self->field258 - begin) >> 2);
    begin = self->field1CC;
    func_004CC384(begin, (s32) (self->field1D4 - begin) >> 2);
    begin = self->field1C0;
    func_004CC384(begin, (s32) (self->field1C8 - begin) >> 2);
    begin = self->field0D0;
    func_004CC2DC(begin, (s32) (self->field0D8 - begin) >> 2);
    func_004CC5A4(self->field0AC, self->field0B0, 0);
    begin = self->field0AC;
    func_004CC3C4(begin, (s32) (self->field0B4 - begin) >> 2);
#ifndef VERSION_SCPS_15096
    func_004CC5A4(self->field0A0, self->field0A4, 0);
    begin = self->field0A0;
    func_004CC3C4(begin, (s32) (self->field0A8 - begin) >> 2);
#endif
    begin = self->field090;
    func_004CC3A4(begin, (s32) (self->field098 - begin) >> 2);
    begin = self->field080;
    func_004CC3A4(begin, (s32) (self->field088 - begin) >> 2);
    begin = self->field074;
    func_004CC2DC(begin, (s32) (self->field07C - begin) >> 2);
    s32 first = self->field064;
    func_004CC5A4(first, self->field068, 0);
    func_004CC450(&self->field064);
    header8 = (u8 *)self->field008 - 12;
    ref8 = M2C_FIELD(header8, s32 *, 8);
    M2C_FIELD(header8, s32 *, 8) = (s32) (ref8 - 1);
    if (ref8 <= 0) {
        func_00627FC0(header8, &sp);
    }
    func_00626C70(&sp);
    func_0049C148(&self->field008);
    header4 = (u8 *)self->field004 - 12;
    ref4 = M2C_FIELD(header4, s32 *, 8);
    M2C_FIELD(header4, s32 *, 8) = (s32) (ref4 - 1);
    if (ref4 <= 0) {
        func_00627FC0(header4, &sp);
    }
    func_00626C70(&sp);
    func_0049C148(&self->field004);
}
