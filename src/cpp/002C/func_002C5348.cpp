#include "common.h"
#include "m2c_ee_packed.h"

/* Layouts inferred from the switch, track helper calls and timed transitions. */
struct Pair_001E8BE8 { u128 a, b; };
typedef Pair_001E8BE8 Key;
struct Item;
struct Track { s32 id, unk4, frame, unkC; };
struct Menu {
    u8 pad0[0x20];
    Track tracks[6];
    void *ui;
    s32 frame, state, unk8C, value, count, mode;
    s32 unk9C, unkA0, unkA4, mask, selected;
    f32 timer;
    s32 status, handle, unkBC;
    u8 data[0x280];
};
struct Input {
    u8 pad0[0x10];
    u8 ready;
    u8 pad11[0x34 - 0x11];
    s32 status, unk38, value, unk40, mode;
};

extern "C" {
extern s8 D_0072C798;
extern Input D_00771530;
extern f32 D_00635488;
extern Key D_006FAA40, D_006FAA60, D_006FAA80, D_006FAAA0;
extern char D_006FAAC0[], D_006FAAC8[], D_006FAAD8[], D_006FAAF0[], D_006FAB08[];
void func_002565D8(Input *);
void func_00256640(Input *);
void func_001E45A0(void *, s32);
void func_001E71C0(void *);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, m2c_ee_v4si);
#else
void func_001E7614(void *, m2c_ee_v4si, u8);
#endif
s32 func_001E8BE8(const char *, const char *, Key);
void func_001F0268(Item *);
Item *func_003704E8(s32);
s32 func_0037052C(s32);
void func_002BFCD8();
void func_002BFCF4();
void func_002C5140(void *, Track *);
s32 func_002C5178(void *, Track *);
void func_002C525C(void *, Track *, s32);
s32 func_0054835C(void *);
void func_00548414(void *);
void *memset(void *, int, unsigned int);
}

static inline Input *input()
{
    if (!D_0072C798) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    return &D_00771530;
}

static inline s32 tick(Menu *m)
{
    m->timer -= D_00635488;
    /* matching device: prepare the guard address before the timer store, then read it. */
    asm("" : : "m"(D_0072C798) : "memory");
    return input()->status;
}

static inline void release(Menu *m)
{
    if ((u8)func_0037052C(m->handle))
        func_001F0268(func_003704E8(m->handle));
}

/* matching device: the generic vector helper stays out of line in the shared prompt path. */
static inline __attribute__((always_inline)) m2c_ee_v4si position(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return __builtin_mips5900_ppacw((m2c_ee_v4si)zw, (m2c_ee_v4si)xy);
}

/* matching device: keep the key copy and packed position in the calling case. */
static inline __attribute__((always_inline)) void show(Menu *m, const char *text, const Key &src)
{
    Key key = src;
    m->handle = func_001E8BE8(D_006FAAC0, text, key);
#ifdef VERSION_SCPS_15096
    func_001E7614(func_003704E8(m->handle), position(64, 128, 1, 1));
#else
    func_001E7614(func_003704E8(m->handle), position(64, 128, 1, 1), 0);
#endif
    func_001E45A0(func_003704E8(m->handle), 0);
    func_001E71C0(func_003704E8(m->handle));
}

static inline void change(Menu *m, s32 state)
{
    m->frame = 0;
    m->state = state;
}

/* matching device: allow the common tails of the three prompts to merge. */
static inline __attribute__((always_inline)) void prompt(Menu *m, const char *text,
                                                       const Key &key, bool last)
{
    if (++m->frame == 1) {
        release(m);
        show(m, text, key);
        m->selected = 1;
        m->timer = 5.0f;
        func_002C5140(m->ui, m->tracks);
    } else if (m->frame >= 5) {
        s32 choice = func_0054835C(m);
        func_002C525C(m->ui, m->tracks, m->selected);
        if (choice >= 0) {
            release(m);
            if (choice == 0)
                change(m, last ? 8 : 7);
            else if (choice == 1) {
                if (last) {
                    m->state = 0;
                    m->status = -1;
                    memset(m->data, 0, sizeof(m->data));
                    release(m);
                } else {
                    change(m, 6);
                }
            }
        }
    } else {
        func_002C5178(m->ui, m->tracks);
    }
}

extern "C" void func_002C5348(Menu *m)
{
    func_00256640(input());
    u8 ready = input()->ready;
    switch (m->state) {
    case 0:
        m->state = 1;
        m->unk9C = 0;
        m->unkA0 = 0;
        m->mask = 0;
        m->unkA4 = 0;
        m->frame = 0;
        break;
    case 1:
        if (++m->frame == 1) {
            show(m, D_006FAAC8, D_006FAA40);
            m->timer = 2.0f;
        }
        m->timer -= D_00635488;
        if (m->timer > 1.0f || !ready || input()->status == -1)
            break;
        if (input()->status == 2) {
            m->status = input()->status;
            /* matching device: finish the write before rechecking the guard. */
            asm("" : : : "memory");
            m->mode = input()->mode;
            /* matching device: finish the write before rechecking the guard. */
            asm("" : : : "memory");
            m->value = input()->value;
            m->frame = 0;
            if (m->mode == 0)
                m->state = 3;
            else if (m->mode == 1) {
                m->state = 2;
                m->frame = 0;
            } else
                m->state = 4;
        } else {
            change(m, 4);
        }
        break;
    case 2:
        if (ready) {
            if (tick(m) == 2)
                func_00548414(m);
            else
                change(m, 4);
        }
        break;
    case 3:
        if (ready) {
            if (tick(m) != 2) {
                change(m, 4);
            } else if (m->timer < 0.0f) {
                release(m);
                if (!m->mode || m->mask || m->value >= 87)
                    change(m, 7);
                else if (m->mode == 1)
                    change(m, 5);
                else
                    change(m, 4);
                m->frame = 0;
            }
        }
        break;
    case 4:
        prompt(m, D_006FAAD8, D_006FAA60, false);
        break;
    case 5:
        prompt(m, D_006FAAF0, D_006FAA80, false);
        break;
    case 6:
        prompt(m, D_006FAB08, D_006FAAA0, true);
        break;
    case 7:
        func_002BFCD8();
        m->state = 9;
        break;
    case 8:
        func_002BFCF4();
        m->state = 9;
        break;
    case 9:
        break;
    }
}
