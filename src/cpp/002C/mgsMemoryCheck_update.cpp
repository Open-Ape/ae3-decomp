#include "common.h"
#include "m2c_ee_packed.h"
#include "screen_layout.h"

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
extern f32 game_pictureTime;
extern Key D_006FAA40, D_006FAA60, D_006FAA80, D_006FAAA0;
extern char D_006FAAC0[], D_006FAAC8[], D_006FAAD8[], D_006FAAF0[], D_006FAB08[];
void MemoryCard_construct(Input *);
void MemoryCard_update(Input *);
void TextLabel_setShowsNextPage(void *, s32);
void TextLabel_ignoreButtons(void *);
s32 text_create(const char *, const char *, Key);
void CTask_kill(Item *);
Item *SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
void MGSMCCheckScene_requestContinue();
void MGSMCCheckScene_requestExit();
void mgsMemoryCheck_resetAnswers(void *, Track *);
s32 mgsMemoryCheck_openAnswers(void *, Track *);
void mgsMemoryCheck_drawAnswers(void *, Track *, s32);
s32 mgsMemoryCheck_chooseAnswer(void *);
void mgsMemoryCheck_findSaves(void *);
void *memset(void *, int, unsigned int);
}

static inline Input *input()
{
    if (!D_0072C798) {
        MemoryCard_construct(&D_00771530);
        D_0072C798 = 1;
    }
    return &D_00771530;
}

static inline s32 tick(Menu *m)
{
    m->timer -= game_pictureTime;
    /* matching device: prepare the guard address before the timer store, then read it. */
    asm("" : : "m"(D_0072C798) : "memory");
    return input()->status;
}

static inline void release(Menu *m)
{
    if ((u8)SHandle_isAlive(m->handle))
        CTask_kill(SHandle_h2p(m->handle));
}

/* matching device: the generic vector helper stays out of line in the shared prompt path. */
static inline __attribute__((always_inline)) s128 position(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    m2c_ee_v4si packed = __builtin_mips5900_ppacw((m2c_ee_v4si)zw, (m2c_ee_v4si)xy);
    return (s128)packed;
}

/* matching device: keep the key copy and packed position in the calling case. */
static inline __attribute__((always_inline)) void show(Menu *m, const char *text, const Key &src)
{
    Key key = src;
    m->handle = text_create(D_006FAAC0, text, key);
    PLACE_LABEL(SHandle_h2p(m->handle), position(64, 128, 1, 1));
    TextLabel_setShowsNextPage(SHandle_h2p(m->handle), 0);
    TextLabel_ignoreButtons(SHandle_h2p(m->handle));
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
        mgsMemoryCheck_resetAnswers(m->ui, m->tracks);
    } else if (m->frame >= 5) {
        s32 choice = mgsMemoryCheck_chooseAnswer(m);
        mgsMemoryCheck_drawAnswers(m->ui, m->tracks, m->selected);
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
        mgsMemoryCheck_openAnswers(m->ui, m->tracks);
    }
}

/* Checks step by step before Mesal Gear Solid whether a memory card with enough space is there and asks the player
 * whether to go on without one. */
extern "C" void mgsMemoryCheck_update(Menu *m)
{
    MemoryCard_update(input());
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
        m->timer -= game_pictureTime;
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
                mgsMemoryCheck_findSaves(m);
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
        MGSMCCheckScene_requestContinue();
        m->state = 9;
        break;
    case 8:
        MGSMCCheckScene_requestExit();
        m->state = 9;
        break;
    case 9:
        break;
    }
}
