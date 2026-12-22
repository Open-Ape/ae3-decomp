#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the alternate position sums. */
typedef float Vec __attribute__((vector_size(16)));
/* Inferred from the page, list navigation and two-quadword key copies. */
struct Key { u128 lo, hi; };
struct Row { s32 id, status, field8; };
struct Layout { const char *name; f32 x, y; s32 fieldC, field10; };
struct Header { u8 pad[8]; f32 end; };
struct Model { Header *head; };
struct Part { u8 pad[0x2C]; f32 x, y; u8 pad34[0x3C]; f32 dx, field74, dy; u8 pad7C[12]; Model *model; };
struct Page { u8 pad[0xC]; Row *rows; u8 rest[8]; };
struct Dialog { u32 field0; };
struct Menu {
    s32 field0, state, field8;
    Page page;
    u8 anim[0x10], wait[4];
    Dialog *dialog;
    u32 field3C;
    s128 position;
    Vec offset;
    Key move, confirm, back, keyC0, keyE0, error, image;
    u8 pad140[0x90];
    s32 selected;
    u8 done;
    u8 pad1D5[3];
    s32 phase, first, second, third;
    u8 pad1E8[8];
    u8 detail[0x40];
    s32 delay;
};
extern "C" {
extern char D_00699D38[], D_006E5068[], D_006E5160[], D_006E5250[], D_006E5260[];
extern char D_006E5238[], D_006E5270[];
extern char D_006E4FF8[], D_006E5150[], D_006E5288[], D_006E52A0[], D_006E52B8[];
extern char D_006E52C8[], D_006E52E0[], D_006E5300[], D_006E5310[];
extern u8 D_006354D0;
Part *func_002A8FFC(Page *, const char *);
void func_002223F8(void *, s32);
s32 func_00222340(void *);
s32 func_00222348(void *);
const char *func_00222350(void *);
void func_00221FB8(void *, void *);
/* matching device: this caller passes the detail record; the matched definition declares no parameter. */
void func_00222070(void *);
void func_002228EC(char *, s32);
extern Layout D_006E56B8[];
void func_001E45A0(s32, s32);
s32 func_001E497C(s32);
void func_001E744C(s32, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(s32, s128);
#define PLACE_LABEL(label, position) func_001E7614(label, position)
#else
void func_001E7614(s32, s128, u8);
#define PLACE_LABEL(label, position) func_001E7614(label, position, 0)
#endif
s32 func_001E8BE8(const char *, const char *, const Key *);
void func_001F0268(s32);
void func_0022235C(void *, s32, u8);
void func_00222410(void *);
void func_00222960(Menu *, s32, s32);
void func_00222A14(Menu *, s32);
void func_002236D8(Menu *);
/* matching device: this caller also loads the selection as a second argument, which the matched definition does not read. */
void func_00224554(Menu *, s32);
void func_002A7A24(Dialog *, s32, s32, s32, u8, u8);
void func_002A7AF8(Dialog *);
void func_002A7B3C(Dialog *);
void func_002A7B54(Dialog *);
/* matching device: s32 return (u8 in the matched definition): the caller tests the result without masking it. */
s32 func_002A7B6C(Dialog *);
s32 func_002A7B78(Dialog *);
void func_002A7B84(Dialog *, f32, f32);
/* matching device: the three scale factors are forwarded by the callee, whose matched definition does not name them. */
void func_002A8988(Part *, f32, f32, f32);
Part *func_002A8F60(Page *, const Key *);
void func_002A9030(Page *, const char *, u8);
void func_002A9084(Page *, u8);
void func_002A9174(Page *);
void func_0035AB88(Key *, const char *);
s32 func_00362178(const Key *);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
void func_00388780(void *);
s32 func_00388858(void *);
s32 func_0038AA78(void *, s32);
s32 sprintf(char *, const char *, ...);
}
void *operator new(unsigned int);
void operator delete(void *) throw();

static inline void release(const s32 &handle)
{
    if ((u8)func_0037052C(handle))
        func_001F0268(func_003704E8(handle));
}

/* matching device: preserve a separate key copy before each lookup. */
static inline __attribute__((always_inline)) void show(Menu *m, s32 &handle,
                                                      const char *text, Key &key)
{
    key = m->image;
    handle = func_001E8BE8(D_006E5160, text, &key);
    func_001E744C(func_003704E8(handle), 1);
    PLACE_LABEL(func_003704E8(handle), m->position);
}

static inline s128 nextPosition(Menu *m)
{
    Vec v = (Vec)m->position;
    return (s128)__builtin_mips5900_vadd(15, v, m->offset, v);
}

extern "C" void func_0022389C(Menu *m)
{
    char text[64];
    Key key, partKey;
    void *wait = m->wait;
    void *anim = m->anim;
    func_00222410(anim);
    if (func_00388858(wait)) {
        func_00388780(wait);
        return;
    }
    Page *page = &m->page;
    if (m->dialog) {
        func_002A7B3C(m->dialog);
        func_002A7B54(m->dialog);
    }
    func_002A9174(page);
    if ((u32)(m->selected - 5) < 2)
        func_002223F8(anim, 10);
    switch (m->state) {
    case 1: {
        func_00222A14(m, 0);
        m->state = 2;
        func_002236D8(m);
        Part *p = func_002A8FFC(page, D_006E4FF8);
        if (p)
            p->dy = p->dx = -0.08f;
        break;
    }
    case 2: {
        func_002A9030(page, D_006E5068, 1);
        func_0022235C(anim, 180, 1);
        void *pad = D_00699D38;
        s32 old = m->selected;
        s32 direction = func_0038AA78(pad, 4);
#ifndef VERSION_SCPS_15096
        /* matching device: the two empty barriers lengthen the live range of pad, so it gets s6 and
           the page copy in the row loop gets s5. */
        asm("" : "+r"(direction));
        asm("" : "+r"(direction));
#endif
        if (direction == 4 || direction == 8)
            ++m->selected;
        if (direction == 3 || direction == 7)
            --m->selected;
        if (m->selected < 0)
            m->selected = 0;
        if (m->selected >= 8)
            m->selected = 7;
        if (old != m->selected || !(u8)func_0037052C(m->first)) {
            release(m->first);
            release(m->second);
            s32 selected = m->selected;
            Row *rows = m->page.rows;
            s32 off = selected * sizeof(Row);
            if (((Row *)((u8 *)rows + off))->status == 0) {
                show(m, m->first, D_006E5250, partKey);
            } else {
                sprintf(text, D_006E5238, m->selected);
                show(m, m->first, text, key);
                sprintf(text, D_006E5270, m->selected);
                show(m, m->second, text, key);
            }
            func_00222960(m, m->selected != 0, m->selected != 7);
            func_00362178(&m->move);
        }
        for (s32 i = 0; i < 8; ++i) {
            Layout *base = D_006E56B8;
            s32 off = i * 20;
            func_0035AB88(&partKey, ((Layout *)((u8 *)base + off))->name);
            Part *part = func_002A8F60(page, &partKey);
            /* matching device: hides the table base from cse, so the second address stays (base + off)
               and takes the base register. */
            asm("" : "+r"(base));
            f32 y = ((Layout *)((u8 *)base + off))->y - m->selected * 3.5999997f;
            f32 shade = 1.0f;
            part->x = 0.5f;
            part->y = y;
            if (i != m->selected)
                shade = 0.4f;
            func_002A8988(part, shade, shade, shade);
        }
        if (func_0038AA78(pad, 0) == 6) {
            release(m->first);
            release(m->second);
            func_00362178(&m->back);
            m->state = 9;
            func_002A9084(page, 0);
        } else if (func_0038AA78(pad, 0) == 5) {
            s32 selected = m->selected;
            Row *rows = m->page.rows;
            s32 off = selected * sizeof(Row);
            if (((Row *)((u8 *)rows + off))->status == 2) {
                release(m->first);
                release(m->second);
                sprintf(text, D_006E5238, m->selected);
                show(m, m->first, text, key);
                key = m->image;
                m->second = func_001E8BE8(D_006E5160, D_006E5260, &key);
                PLACE_LABEL(func_003704E8(m->second), m->position);
                func_001E744C(func_003704E8(m->second), 1);
                func_001E45A0(func_003704E8(m->second), 0);
                m->state = 3;
                m->delay = 30;
                func_002A9030(page, D_006E5068, 0);
                func_00362178(&m->confirm);
                func_00222960(m, 0, 0);
            } else {
                func_00362178(&m->error);
            }
        }
        break;
    }
    case 3:
        func_0022235C(anim, 180, 1);
        if (!m->dialog && m->delay-- < 0) {
            Dialog *d = (Dialog *)operator new(sizeof(Dialog));
            func_002A7A24(d, 0, 0, 5, 1, 1);
            m->dialog = d;
            func_002A7B84(d, 0.0f, 0.04f);
        }
        if (m->dialog && func_002A7B6C(m->dialog)) {
            switch (func_002A7B78(m->dialog)) {
            case 0:
                func_00224554(m, m->selected);
                break;
            case 1:
            case 2:
                release(m->first);
                release(m->second);
                m->state = 2;
                break;
            }
            if (m->dialog) {
                Dialog *d = m->dialog;
                func_002A7AF8(d);
                operator delete(d);
            }
            m->dialog = 0;
        }
        break;
    case 4: {
        if (!func_001E497C(func_003704E8(m->first)))
            break;
        release(m->first);
        release(m->second);
        release(m->third);
        switch (m->phase) {
        case 0: {
            void *detail = m->detail;
            const char *name = !func_00222340(detail) ? D_006E52A0 : D_006E5288;
            key = m->image;
            m->first = func_001E8BE8(D_006E5160, name, &key);
            PLACE_LABEL(func_003704E8(m->first), m->position);
            m->phase = 1;
            func_0035AB88(&partKey, !func_00222340(detail) ? D_006E52C8 : D_006E52B8);
            func_00362178(&partKey);
            break;
        }
        case 1: {
#ifndef VERSION_SCPS_15096
            u8 alternate = D_006354D0;
#endif
            void *detail = m->detail;
            if (!func_00222340(detail)) {
                sprintf(text, D_006E52E0, func_00222348(detail) + 1);
                key = m->image;
                m->first = func_001E8BE8(D_006E5160, text, &key);
#ifdef VERSION_SCPS_15096
                PLACE_LABEL(func_003704E8(m->first), m->position);
#else
                if (alternate)
                    PLACE_LABEL(func_003704E8(m->first), nextPosition(m));
                else
                    PLACE_LABEL(func_003704E8(m->first), m->position);
#endif
                key = m->image;
                m->second = func_001E8BE8(D_006E5160, D_006E5300, &key);
                PLACE_LABEL(func_003704E8(m->second), m->position);
                func_001E744C(func_003704E8(m->second), 1);
                m->phase = 2;
                func_00221FB8(detail, anim);
            } else {
                const char *name = func_00222350(detail);
                sprintf(text, D_006E5310, name);
                key = m->image;
                m->first = func_001E8BE8(D_006E5150, text, &key);
#ifdef VERSION_SCPS_15096
                PLACE_LABEL(func_003704E8(m->first), nextPosition(m));
#else
                if (alternate) {
                    Vec step = m->offset;
                    Vec v = (Vec)m->position;
                    v = __builtin_mips5900_vadd(15, v, step, v);
                    v = __builtin_mips5900_vadd(15, v, step, v);
                    s128 bits = (s128)v;
                    PLACE_LABEL(func_003704E8(m->first), (s128)bits);
                } else {
                    PLACE_LABEL(func_003704E8(m->first), nextPosition(m));
                }
#endif
                key = m->image;
                m->second = func_001E8BE8(D_006E5160, D_006E5300, &key);
#ifdef VERSION_SCPS_15096
                PLACE_LABEL(func_003704E8(m->second), nextPosition(m));
#else
                if (alternate)
                    PLACE_LABEL(func_003704E8(m->second), m->position);
                else
                    PLACE_LABEL(func_003704E8(m->second), nextPosition(m));
#endif
                func_001E744C(func_003704E8(m->second), 1);
                func_002228EC(text, *(const s32 *)(name + 0x24));
                key = m->image;
                m->third = func_001E8BE8(D_006E5160, text, &key);
#ifdef VERSION_SCPS_15096
                PLACE_LABEL(func_003704E8(m->third), m->position);
#else
                if (alternate)
                    PLACE_LABEL(func_003704E8(m->third), nextPosition(m));
                else
                    PLACE_LABEL(func_003704E8(m->third), m->position);
#endif
                func_001E744C(func_003704E8(m->third), 1);
                m->phase = 2;
                func_00222070(detail);
                func_00362178(&m->keyC0);
            }
            break;
        }
        case 2:
            m->state = 8;
            m->delay = 30;
            break;
        }
        break;
    }
    case 5:
        if (func_001E497C(func_003704E8(m->second))) {
            release(m->first);
            release(m->second);
            m->state = 8;
            m->delay = 30;
        }
        break;
    case 7:
        if (func_001E497C(func_003704E8(m->first))) {
            release(m->first);
            m->state = 2;
        }
        break;
    case 8:
        if (m->delay-- < 0)
            m->state = 2;
        break;
    case 9:
        m->done = 1;
        break;
    }
}
