/* matching device: -mvu0-use-vf1-vf31 and -fforce-addr keep the default vector and field addresses in registers. */
#include "text_panel.h"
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

/* The words of a vector as numbers; the functions that empty one take them like that. */
#define WORD(member) (*(s32 *)&self->member)

/* Destroys the state of a text with all its lists. */
void func_004CB1A0(TextPanel *self)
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

    initial = WORD(nextPage);
    if (initial != 0) {
        func_0038D4FC(initial);
        owned = WORD(nextPage);
        if (owned != 0) {
            func_0038D4FC(owned);
            _ZdlPv(owned);
        }
        WORD(nextPage) = 0;
    }
    func_004CC314(WORD(tints.first), WORD(tints.last), 0);
    func_004CC314(WORD(shades.first), WORD(shades.last), 0);
    func_004CBB5C(self);
    func_004CB46C(self);
    handleB8 = WORD(given);
    if (handleB8 != 0) {
        func_001E2194(handleB8, &D_006DB8E8);
        WORD(given) = 0;
    }
    handleBC = WORD(plain);
    if (handleBC != 0) {
        func_001E2194(handleBC, &D_006DB8E8);
        WORD(plain) = 0;
    }
    func_004CC26C(WORD(ownCommands.first), WORD(ownCommands.last), 0);
    firstEntry = WORD(ownCommands.first);
    lastEntry = WORD(ownCommands.last);
    /* Erasing the entire range leaves a zero-length tail to move. */
    memmove((void *)firstEntry, (void *)lastEntry, 0);
    s32 len = ((lastEntry - firstEntry) >> 2) * 4;
    s32 end = WORD(ownCommands.last);
    end -= len;
    self->moved = 0;
#ifdef VERSION_SCPS_15096
    /* matching device: the store as an asm instruction stays behind the other stores. */
    asm("sqc2 $vf0,%0" : "=m"(self->place));
    WORD(ownCommands.last) = end;
#else
    /* matching device: clear the byte before the vector store while updating the end pointer. */
    asm("" : "+r"(end) : "m"(self->moved));
    *(v4sf *)&self->place = origin;
    WORD(ownCommands.last) = end;
    func_004CC48C(&self->widths);
    func_004CC474(&self->widths);
#endif
    func_004CC5A4(WORD(page.first), WORD(page.last), 0);
    begin = WORD(page.first);
    func_004CC3C4(begin, (s32) (WORD(page.limit) - begin) >> 2);
    begin = WORD(shades.first);
    func_004CC384(begin, (s32) (WORD(shades.limit) - begin) >> 2);
    begin = WORD(tints.first);
    func_004CC384(begin, (s32) (WORD(tints.limit) - begin) >> 2);
    begin = WORD(ownCommands.first);
    func_004CC2DC(begin, (s32) (WORD(ownCommands.limit) - begin) >> 2);
    func_004CC5A4(WORD(line.first), WORD(line.last), 0);
    begin = WORD(line.first);
    func_004CC3C4(begin, (s32) (WORD(line.limit) - begin) >> 2);
#ifndef VERSION_SCPS_15096
    func_004CC5A4(WORD(letters.first), WORD(letters.last), 0);
    begin = WORD(letters.first);
    func_004CC3C4(begin, (s32) (WORD(letters.limit) - begin) >> 2);
#endif
    begin = WORD(readings.first);
    func_004CC3A4(begin, (s32) (WORD(readings.limit) - begin) >> 2);
    begin = WORD(texts.first);
    func_004CC3A4(begin, (s32) (WORD(texts.limit) - begin) >> 2);
    begin = WORD(commands.first);
    func_004CC2DC(begin, (s32) (WORD(commands.limit) - begin) >> 2);
    s32 first = WORD(reading.first);
    func_004CC5A4(first, WORD(reading.last), 0);
    func_004CC450(&self->reading);
    header8 = (u8 *)self->key - 12;
    ref8 = M2C_FIELD(header8, s32 *, 8);
    M2C_FIELD(header8, s32 *, 8) = (s32) (ref8 - 1);
    if (ref8 <= 0) {
        func_00627FC0(header8, &sp);
    }
    func_00626C70(&sp);
    func_0049C148(&self->key);
    header4 = (u8 *)self->fileName - 12;
    ref4 = M2C_FIELD(header4, s32 *, 8);
    M2C_FIELD(header4, s32 *, 8) = (s32) (ref4 - 1);
    if (ref4 <= 0) {
        func_00627FC0(header4, &sp);
    }
    func_00626C70(&sp);
    func_0049C148(&self->fileName);
}
