#include "common.h"

/* Layout inferred from the two handle releases and the reverse walk of four six-byte entries. */
typedef struct { u16 x, y; } Pos;
typedef struct {
    u8 pad[0x1C0];
    Pos position;
    u8 pad1C4[12];
    u8 entries[4][6];
#ifdef VERSION_SCPS_15096
    u8 pad1E8[0x56C];
#else
    u8 pad1E8[0x574];
#endif
    s32 first, second;
    u32 pad764;
    void *owned;
} State;
typedef struct { s128 lo, hi; } Name;

extern const Name D_00700B90;
void ***func_00281870(void);
s32 func_0028197C(void ***, const s128 *);
void func_002801EC(void *, s32);
void _ZdlPv(void *);
s32 func_001651E4(Pos *);
void func_00165220(u16 *);
void func_00275C90(void *);

void func_00551760(State *self)
{
    Name key;
    void ***context = func_00281870();
    void *owner;
    u8 (*cursor)[6];
    Pos *position;

    key = D_00700B90;
    owner = (void *)func_0028197C(context, &key.lo);
    if (self->first)
        func_002801EC(owner, self->first);
    if (self->second)
        func_002801EC(owner, self->second);
    _ZdlPv(self->owned);

    cursor = self->entries + 4;
    if ((u32)self + 0x1D0 != 0) {
        u8 (*begin)[6] = self->entries;
        for (;;) {
            /* matching device: keep the cursor and bound live at the loop head before the decrement. */
            __asm__ volatile("" : "+r"(cursor) : "r"(begin));
            if (begin == cursor)
                break;
            --cursor;
        }
    }
    position = &self->position;
    if (func_001651E4(position))
        func_00165220(&position->x);
    func_00275C90(self);
}
