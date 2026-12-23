#include "common.h"

/* Layouts inferred from field offsets and the step initialization calls. */
struct Handler {
    const void *vt;
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);

struct Body {
    u8 pad[0x148];
    s32 unk148;
    f32 unk14C;
    s32 unk150;
    f32 unk154;
    f32 unk158;
    u8 pad15C[0x170 - 0x15C];
    s32 unk170;
};

extern s8 D_00735AF0;
extern Handler D_00735B00;
extern const void *D_006ACE40;
extern s8 D_00735AF8;
extern Handler D_00735B08;
extern const void *D_006ACE30;

struct Name { s128 lo, hi; };
extern "C" {
void func_00182FC8(void *, int);
void *func_00207F78();
s32 *func_002716BC();
void Octaword_fromText(Name *, const char *);
void func_00371424(s32 *, Name *, s32);
int snprintf(char *, u32, const char *, ...);
extern char D_006D55A0[];

int func_001B7838(u8 *p)
{
    char buffer[32] __attribute__((aligned(16)));
    Name name;
    /* matching device: keep the first step address in a0 through guard initialization. */
    register void *first asm("a0") = p + 0x454;
    if (!D_00735AF0) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00735AF0 = 1;
        D_00735B00.vt = &D_006ACE40;
    }
    if (!D_00735AF8) {
        /* matching device: store the guard before installing its table. */
        *(volatile s8 *)&D_00735AF8 = 1;
        D_00735B08.vt = &D_006ACE30;
    }

    Body *b = *(Body **)(p + 0x28);
    b->unk170 = 1;
    b->unk150 = -1;
    b->unk148 = -1;
    b->unk158 = b->unk14C = b->unk154 = 0.0f;
    func_0018B5E8(first, 1);

    State *state = (State *)(p + 0x4F0);
    state->item = (*(Table **)(p + 0x70))->get(13);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler **)(p + 0x524) = &D_00735B00;
    Name *dest = &name;
    func_0018B5E8(p + 0x530, 3);
    *(f32 *)(p + 0x628) = 0.2f;
    *(s32 *)(p + 0x62C) = 50;
    *(f32 *)(p + 0x624) = 0.2f;
    *(Handler **)(p + 0x638) = &D_00735B08;
    func_0018B5E8(p + 0x63C, 3);
    func_00182FC8(p + 0xEF0, 2);
    snprintf(buffer, 32, D_006D55A0, func_00207F78());
    s32 *target = func_002716BC();
    Octaword_fromText(dest, buffer);
    func_00371424(target, dest, 1);
    return 0;
}
}
