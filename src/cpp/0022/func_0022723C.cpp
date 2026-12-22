#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the page, list navigation and two-quadword key copies. */
struct Key { u128 lo, hi; };
struct Row { s32 id, status, field8; };
struct Layout { const char *name; f32 x, y; s32 fieldC, field10; };
struct Header { u8 pad[8]; f32 end; };
struct Model { Header *head; };
struct Part { u8 pad[0x28]; f32 frame, x, y; u8 pad34[0x54]; Model *model; };
struct Page { u8 pad[0xC]; Row *rows; u8 rest[8]; };
struct Dialog { u32 field0; };
struct Menu {
    s32 field0, state, field8;
    Page page;
    u8 anim[0x10], wait[4];
    Dialog *dialog;
    u32 field3C;
    s128 position;
    u8 pad50[0x10];
    Key move, confirm, back, keyC0, keyE0, error, image;
    u8 pad140[0x90];
    s32 selected;
    u8 done;
    u8 pad1D5[3];
    s32 delay, phase, id;
    u8 pad1E4[12];
    char name[32];
    s32 first, second, third;
    void *owner;
};
extern "C" {
extern char D_00699D38[], D_006E5068[], D_006E5160[], D_006E5250[], D_006E5260[];
extern char D_006E5568[], D_006E5580[];
extern char D_006E5598[], D_006E55B0[], D_006E55C0[], D_006E55E0[], D_006E5150[];
void func_00229850(void *);
void func_00229868(void *, s32);
void func_002298D0(void *, s32);
/* matching device: the caller uses the value left in v0; the matched definition is declared void. */
s32 func_00229974(void *, s32);
/* matching device: the caller also passes the item id, which the matched definition does not declare. */
s32 func_002299B0(void *, s32);
void func_0026E704(s32 *, s32);
void func_0026E7D8(s32 *);
s32 func_0026E8D4(s32 *, s32);
void *func_0028A31C();
s32 func_0028A3D0(void *, const char *, s32, s32);
/* matching device: the caller passes three arguments; the matched definition declares only the first. */
void func_0028A820(void *, const char *, s32);
Part *func_002A8FFC(Page *, const char *);
void func_002A8930(Part *, s32);
void func_0038D9CC(Model *, s32);
void func_00222C3C(Menu *, u8);
void func_001E7464(s32, s32);
void func_001E7484(s32, s32);
extern Layout D_006E5868[];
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
void func_002271BC(Menu *);
void func_00227DB8(Menu *, s32);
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

extern "C" void func_0022723C(Menu *m)
{
    char text[64];
    Key key, partKey;
    s32 load, unload;
    void *wait = m->wait;
    void *anim = m->anim;
    func_00222410(anim);
    func_00229850(m->owner);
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
    switch (m->state) {
    case 1:
        func_00222A14(m, 3);
        func_002271BC(m);
        m->state = 2;
        break;
    case 2: {
        func_0022235C(anim, 180, 1);
        func_002A9030(page, D_006E5068, 1);
        void *pad = D_00699D38;
        s32 old = m->selected;
        s32 direction = func_0038AA78(pad, 4);
        if (direction == 4 || direction == 8)
            ++m->selected;
        if (direction == 3 || direction == 7)
            --m->selected;
        if (m->selected < 0)
            m->selected = 0;
        if (m->selected >= 5)
            m->selected = 4;
        if (old != m->selected || !(u8)func_0037052C(m->first)) {
            release(m->first);
            release(m->second);
            s32 selected = m->selected;
            Row *rows = m->page.rows;
            s32 off = selected * sizeof(Row);
            if (((Row *)((u8 *)rows + off))->status == 0) {
                show(m, m->first, D_006E5250, partKey);
            } else {
                sprintf(text, D_006E5568, m->selected);
                show(m, m->first, text, key);
                sprintf(text, D_006E5580, m->selected);
                show(m, m->second, text, key);
            }
            func_00222960(m, m->selected != 0, m->selected != 4);
            func_00362178(&m->move);
        }
        for (s32 i = 0; i < 5; ++i) {
            Layout *base = D_006E5868;
            s32 off = i * 20;
            func_0035AB88(&partKey, ((Layout *)((u8 *)base + off))->name);
            Part *part = func_002A8F60(page, &partKey);
#ifdef VERSION_SCPS_15096
            /* matching device: hides the table base from cse, so the second address stays (base + off)
               and takes the base register. */
            asm("" : "+r"(base));
#else
            /* matching device: hides the table base from cse, so the second address stays (base + off)
               and takes the base register; the m and page uses set the saved register order. */
            asm("" : "+r"(base) : "r"(m), "r"(page));
#endif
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
            func_002A9084(page, 0);
            func_00362178(&m->back);
            m->state = 9;
        } else if (func_0038AA78(pad, 0) == 5) {
            s32 selected = m->selected;
            Row *rows = m->page.rows;
            s32 off = selected * sizeof(Row);
            if (((Row *)((u8 *)rows + off))->status == 2) {
                release(m->first);
                release(m->second);
                sprintf(text, D_006E5568, m->selected);
                show(m, m->first, text, key);
                key = m->image;
                m->second = func_001E8BE8(D_006E5160, D_006E5260, &key);
                PLACE_LABEL(func_003704E8(m->second), m->position);
                func_001E744C(func_003704E8(m->second), 1);
                func_001E45A0(func_003704E8(m->second), 0);
                func_002A9030(page, D_006E5068, 0);
                m->state = 3;
                m->delay = 30;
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
                func_00227DB8(m, m->selected);
                break;
            case 1:
            case 2:
                release(m->first);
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
    case 5:
        if (func_001E497C(func_003704E8(m->second))) {
            release(m->first);
            release(m->second);
            release(m->third);
            m->phase = 0;
            m->state = 6;
        }
        break;
    case 6:
        switch (m->phase) {
        case 0:
            if (m->selected == 4) {
                func_00229868(m->owner, m->id);
                func_00222C3C(m, 0);
                m->phase = 1;
            } else {
                release(m->first);
                release(m->second);
                m->state = 8;
                m->delay = 30;
            }
            break;
        case 1:
            if (func_002299B0(m->owner, m->id)) {
                s32 *pload = &load;
                func_0026E704(pload, func_00229974(m->owner, m->id));
                void *manager = func_0028A31C();
                func_0028A3D0(manager, D_006E5598, func_0026E8D4(pload, 0), 1);
                Part *part = func_002A8FFC(page, D_006E55B0);
                if (part) {
                    func_002A8930(part, 1);
                    func_0038D9CC(part->model, 0x80000);
                }
                part = func_002A8FFC(page, D_006E55C0);
                if (part) {
                    func_002A8930(part, 1);
                    part->frame = part->model->head->end - 1.0f;
                }
                release(m->first);
                const char *title = m->name;
                func_0035AB88(&partKey, D_006E55E0);
                m->first = func_001E8BE8(D_006E5150, title, &partKey);
                s32 obj = func_003704E8(m->first);
                PLACE_LABEL(obj, m2c_ee_vec4_bits(256, 350, 1, 1));
                func_001E7464(func_003704E8(m->first), 1);
                func_001E7484(func_003704E8(m->first), 1);
                m->phase = 2;
                func_00362178(&m->keyE0);
                func_0026E7D8(pload);
            }
            break;
        case 2:
            if (func_001E497C(func_003704E8(m->first))) {
                release(m->first);
                func_002A9030(page, D_006E55B0, 0);
                func_002A9030(page, D_006E55C0, 0);
                m->phase = 3;
            }
            break;
        case 3: {
            s32 *punload = &unload;
            func_0026E704(punload, func_00229974(m->owner, m->id));
            void *manager = func_0028A31C();
            func_0028A820(manager, D_006E5598, func_0026E8D4(punload, 0));
            func_002298D0(m->owner, m->id);
            func_00222C3C(m, 1);
            func_002271BC(m);
            m->state = 8;
            m->delay = 30;
            func_0026E7D8(punload);
            break;
        }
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
