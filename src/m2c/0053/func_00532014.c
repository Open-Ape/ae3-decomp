#include "data_select.h"
#include "screen_layout.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack two float lanes for interleaving */
static inline v4si Pair(f32 x, f32 y)
{
    v4si xy;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return xy;
}

typedef struct CardPanel { u8 pad[0x58]; u64 flags; } CardPanel;

extern char D_006F2258[], D_006F1DB8[], D_006F21A0[], D_006F1DB0[], D_006F21B0[], D_006F21B8[], D_006F21C0[];
void func_002B574C(TextMessage *, const char *);
s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001E7708(s32, v4si);
void func_002B4778(CardPanel *, const char *);
void func_002B46E4(CardPanel *, const char *);

/* Sets the choice of a saved game up on the first call. */
void func_00532014(DataSelect *m, McAccess *card, struct CardCursor *cursor, CardPanel *base, CardPanel *main,
                   CardPanel *survival)
{
    if (!m->active) {
        m->card = card;
        m->cursor = cursor;
        m->base = base;
        m->main = main;
        m->survival = survival;
        m->index = -1;
        func_002B574C(&m->label, D_006F2258);
        /* matching device: keep the shared pair in a separate register */
        v4si high;
        __asm__("por %0,$0,%1" : "=r"(high) : "r"(Pair(1.0f, 1.0f)));
        v4si pos = __builtin_mips5900_ppacw(high, Pair(88.0f, 128.0f));
        m->label.place = (s128)pos;
        if (func_0037052C(m->label.handle) & 255)
            PLACE_LABEL(func_003704E8(m->label.handle), pos);
        v4si scale = __builtin_mips5900_ppacw(high, Pair(0.6f, 0.6f));
        m->label.size = (s128)scale;
        if (func_0037052C(m->label.handle) & 255)
            func_001E7708(func_003704E8(m->label.handle), scale);
        m->base->flags |= 12;
        func_002B4778(m->base, D_006F1DB8);
        func_002B4778(m->base, D_006F21A0);
        func_002B46E4(m->base, D_006F1DB0);
        func_002B46E4(m->base, D_006F21B0);
        func_002B46E4(m->base, D_006F21B8);
        func_002B46E4(m->base, D_006F21C0);
        m->percent = 0;
        m->active = 1;
    }
}
