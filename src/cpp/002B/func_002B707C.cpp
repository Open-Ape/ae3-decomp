#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Vec4;

struct ElemRef {
    /* matching device: the const member orders the reference stores in the two sprite calls. */
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

/* A position read back one lane at a time. */
struct Vec4 {
    f32 x, y, z, w;
    Vec4() {}
    void operator=(u128 a) { *(u128 *)this = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(*(u128 *)p));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Name {
    u128 lo, hi;
};

/* matching device: MMI name comparison with a scalar flag. The mask is packed in place, which decides the register
   of the flag that uses the result. */
static inline s32 equalHalf(u128 a, u128 b)
{
    s32 flag;
    u128 t = (u128)__builtin_mips5900_pceqw((v4si)a, (v4si)b);
    __asm__("ppach %0,$0,%0" : "+r"(t));
    s64 n = ~(s64)t;
    __asm__("sltiu %0,%1,1" : "=r"(flag) : "r"(n));
    return flag;
}
static inline bool equals(const Name &a, Name b) { return equalHalf(a.lo, b.lo) && equalHalf(a.hi, b.hi); }

struct Model;
struct Table;

struct Key {
    s32 f0;
    f32 u0, v0, u1, v1;
};
struct Part {
    u8 pad0[0x60];
    f32 x0, y0, x1, y1;
};
struct Sprite {
    s32 id;
    s32 flags;
    u8 pad8[0x30];
    f32 width, height, f40, f44, f48;
    u8 pad4C[0x18];
    f32 u0, v0, u1, v1;
    s32 colors[4];
    s8 layer, mode;

    void Show()
    {
        layer = 0;
        flags |= 0xC;
    }
    void SetSize(f32 w, f32 h)
    {
        width = w;
        height = h;
    }
    void SetColor(s32 c)
    {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
    void SetRect(f32 x0, f32 y0, f32 x1, f32 y1)
    {
        v1 = y1;
        u0 = x0;
        v0 = y0;
        u1 = x1;
    }
};
struct Stock {
    u8 pad0[0x60];
    s32 count[4];
    s32 Get(s32 n) { return count[n]; }
};
struct Config {
    u8 pad0[0xC];
    Stock stock;
    s32 selected;
};

/* The menu object built by the constructor at 0x002B5C44; field names are inferred. */
struct Panel {
    Model *model;
    s8 base[4];
    s8 frame[4];
    s8 gm[4];
    s8 sa[4];
    s8 f14;
    f32 f18[4];
    u8 pad28[0x18];
    Vec4 basePos[4];
    f32 alpha, f84, f88;
    s8 f8C;
    s32 f90;
    f32 frameScale;
    u8 pad98[8];
    Vec4 framePos[4];
    Vec4 gmPos[4];
    f32 gmScale;
    void *f124;
    f32 phaseX[4];
    f32 phaseY[4];
    s32 mode;
    f32 offsetX[4];
    f32 offsetY[4];
    f32 shrink;
    f32 slide;
    s32 f174;
    s32 selected;
    s32 current;
    s32 entries[4];
    u8 f190;
    s32 status[9];
    s32 extra;
    s32 total;
    f32 pulse;
    s32 f1C4;
    Sprite *icons[6];
    Sprite *marks[6];
    f32 glow;
    s32 f1FC;
};

extern "C" {
extern Config D_00649910;
extern f32 D_00692690[];
extern f32 D_006926B0[];
extern s32 D_006926D0[];
extern const Name D_006F7710, D_006F7730, D_006F7750, D_006F7770, D_006F7790;
f32 sinf(f32);
f32 cosf(f32);
s32 strcmp(const char *, const char *) throw();
const Name *func_00207F78();
Table *func_00271710();
void func_002889A8(Sprite *, f32, f32, f32, f32);
void func_00288BD4(Sprite *, s32, u8);
s32 func_002B5BA0(s32);
s32 func_003713F8(Table *, const Name &);
Name func_003714A0(Table *, const Name &);
void func_0038D9CC(Model *, s32);
void func_0038DAC8(Model *, s32, u32);
void func_0038DBF8(Model *, f32, u8);
void func_0038DC78(Model *, s32, u8, f32);
void func_0038E3D0(Model *, s32, s32);
Part *func_0038E4E0(Model *, s32);
Key *func_0038E6CC(Model *, s32, f32);
void func_0038EC34(Model *, s32, f32, f32);
u128 func_0038EE1C(Model *, s32, s32);
void func_0038F5D4(Model *, s32, f32);
void func_0038F998(Model *, s32, f32, f32);
}

static inline bool has(Table *table, Name key) { return func_003713F8(table, key) >= 0; }
static inline Name lookup(Table *table, Name key) { return func_003714A0(table, key); }
static inline void scale(Panel *p, s32 id, f32 s) { func_0038F998(p->model, id, s, s); }

extern "C" void func_002B707C(Panel *self)
{
    Vec4 pos[4];
    s32 i, j;
    Config *config = &D_00649910;

    for (i = 0; i < 4; i++) {
        Vec4 &p = pos[i];
        p = func_0038EE1C(self->model, self->base[i], 4);
    }
    func_0038D9CC(self->model, 8);
    func_0038DBF8(self->model, self->alpha, 0);
    for (i = 0; i < 4; i++) {
        func_0038EC34(self->model, self->base[i], self->offsetX[i], self->offsetY[i]);
        scale(self, self->base[i], self->f18[i] - self->shrink * 0.2f);
        func_0038DC78(self->model, self->base[i], 0, self->alpha * (1.0f - self->shrink * 0.56f));
    }

    if (self->mode == 2) {
        func_0038DAC8(self->model, self->gm[self->selected], 8);
        func_0038E6CC(self->model, self->gm[0], config->stock.Get(self->selected) - 1);
        f32 dx = sinf(self->phaseX[self->selected]) * 0.006f;
        f32 dy = cosf(self->phaseY[self->selected]) * 0.008f;
        s32 item;
        Part *part = func_0038E4E0(self->model, self->gm[0]);

        for (i = 0; i < 6; i++) {
            self->icons[i]->Show();
            func_002889A8(self->icons[i],
                          part->x0 - self->gmPos[0][0] + pos[self->selected][0] + dx - self->slide * 0.06f - (0.12f - i * 0.06f),
                          part->y0 - self->gmPos[0][1] + pos[self->selected][1] + dy,
                          part->x1 - self->gmPos[0][0] + pos[self->selected][0] + dx - self->slide * 0.06f - (0.12f - i * 0.06f),
                          part->y1 - self->gmPos[0][1] + pos[self->selected][1] + dy);
            f32 size = D_00692690[i + 1] + (D_00692690[i] - D_00692690[i + 1]) * self->slide;
            self->icons[i]->f40 = 1.0f;
            self->icons[i]->SetSize(size, size);
            if (self->slide <= 0.0f)
                func_00288BD4(self->icons[i], D_006926D0[i + 1], 1);
            else
                func_00288BD4(self->icons[i], D_006926D0[i], 1);
            s32 color = 0x808080;
            if (self->slide <= 0.0f)
                color += (s32)(D_006926B0[i + 1] * self->alpha * 127.0f) << 24;
            else
                color += (s32)(D_006926B0[i] * self->alpha * 127.0f) << 24;
            self->icons[i]->SetColor(color);

            item = self->current;
            item = item + i - 2;
            if (item < 2)
                item += 7;
            if (item >= 8)
                item -= 7;
            Key *key;
            if (self->status[item] != 2)
                key = func_0038E6CC(self->model, self->gm[0], 11.0f);
            else
                key = func_0038E6CC(self->model, self->gm[0], func_002B5BA0(item - 1));
            self->icons[i]->SetRect(key->u0 + 0.004f, key->v0 + 0.004f, key->u1 - 0.004f, key->v1 - 0.004f);

            bool other = !equals(*func_00207F78(), D_006F7710);
            bool shown;
            /* matching device: the assigned conditional keeps the flag in a byte register, so the branch stays. */
            if (shown = self->status[item] == 2 ? false : other) {
                self->marks[i]->Show();
                self->marks[i]->SetColor(color);
                self->marks[i]->SetSize(0.6f, 0.6f);
                self->marks[i]->f40 = 1.0f;
                func_002889A8(self->marks[i],
                              pos[self->selected][0] + 0.0078f + dx - self->slide * 0.06f - (0.12f - i * 0.06f),
                              pos[self->selected][1] + 0.0089f + dy,
                              pos[self->selected][0] + 0.046875f + 0.0078f + dx - self->slide * 0.06f - (0.12f - i * 0.06f),
                              pos[self->selected][1] + 0.0714285671710968f + 0.0089f + dy);
                self->marks[i]->SetRect(item * 0.09375f, 0.0f, (item + 1) * 0.09375f, 1.0f);
            }
        }

        if (self->slide <= 0.0f) {
            f32 size = D_00692690[3] + (D_00692690[2] - D_00692690[3]) * self->slide + (self->pulse - 1.0f);
            self->icons[2]->f40 = 1.0f;
            self->icons[2]->SetSize(size, size);
        } else {
            f32 size = D_00692690[4] + (D_00692690[3] - D_00692690[4]) * self->slide + (self->pulse - 1.0f);
            self->icons[3]->f40 = 1.0f;
            self->icons[3]->SetSize(size, size);
        }
        item = self->current + 1;
        if (item < 2)
            item += 7;
        if (item >= 8)
            item -= 7;
        if ((self->glow > 0.0f) & (self->status[item] == 2)) {
            s32 color = 0x80808080;
            color += (s32)(self->glow * 32.0f) << 24;
            if (self->slide <= 0.0f) {
                self->icons[2]->layer = 1;
                self->icons[2]->SetColor(color);
            } else {
                self->icons[3]->layer = 1;
                self->icons[3]->SetColor(color);
            }
        }
    }

    for (j = 0; j < 4; j++) {
        f32 dx = sinf(self->phaseX[j]) * 0.006f;
        f32 dy = cosf(self->phaseY[j]) * 0.008f;
        func_0038EC34(self->model, self->gm[j], pos[j][0] - self->gmPos[j][0] + dx, pos[j][1] - self->gmPos[j][1] + dy);
        Stock *stock = &config->stock;
        if (stock->count[j] == 0)
            func_0038DAC8(self->model, self->gm[j], 12);
        else
            func_0038F5D4(self->model, self->gm[j], func_002B5BA0(stock->count[j] - 1));
        if (j == config->selected) {
            func_0038E3D0(self->model, self->gm[j], 0);
            f32 size = self->gmScale + 1.24f;
            func_0038F998(self->model, self->gm[j], size, size);
        } else {
            func_0038DC78(self->model, self->gm[j], 0, self->alpha * (1.0f - self->shrink * 0.46f));
            func_0038E3D0(self->model, self->gm[j], 1);
            f32 size = 0.74f - self->shrink * 0.2f;
            func_0038F998(self->model, self->gm[j], size, size);
        }
    }

    for (j = 0; j < 4; j++) {
        if (j == config->selected) {
            func_0038EC34(self->model, self->frame[j], pos[j][0] - self->framePos[j][0], pos[j][1] - self->framePos[j][1]);
            f32 size = self->frameScale + 1.4f;
            func_0038F998(self->model, self->frame[j], size, size);
            func_0038DC78(self->model, self->frame[j], 0, self->alpha * (1.0f - self->shrink * 0.78f));
        } else {
            func_0038DAC8(self->model, self->frame[j], 8);
        }
    }

    for (j = 0; j < 4; j++) {
        func_0038E3D0(self->model, self->sa[j], 0);
        f32 dx = sinf(self->phaseX[j]) * 0.006f;
        f32 dy = cosf(self->phaseY[j]) * 0.008f;
        func_0038EC34(self->model, self->sa[j], pos[j][0] - self->gmPos[j][0] + dx, pos[j][1] - self->gmPos[j][1] + dy);
        if (j == config->selected) {
            f32 size = 1.0f - self->shrink * 0.2f;
            func_0038F998(self->model, self->sa[j], size, size);
            func_0038DC78(self->model, self->sa[j], 0, self->alpha);
        } else {
            f32 size = 1.0f - self->shrink * 0.5f;
            func_0038F998(self->model, self->sa[j], size, size);
            func_0038DC78(self->model, self->sa[j], 0, self->alpha - self->shrink * 0.43f);
        }
        Stock *stock = &config->stock;
        s32 count = stock->count[j];
        if (count == 2) {
            if (has(func_00271710(), D_006F7730)) {
                func_0038F5D4(self->model, self->sa[j], 0.0f);
            } else {
                Name area = lookup(func_00271710(), D_006F7750);
                if (strcmp("", (const char *)&area) == 0)
                    func_0038DAC8(self->model, self->sa[j], 8);
                else
                    func_0038F5D4(self->model, self->sa[j], 1.0f);
            }
        } else if (count == 1) {
            if (has(func_00271710(), D_006F7770)) {
                func_0038F5D4(self->model, self->sa[j], 0.0f);
            } else {
                Name area = lookup(func_00271710(), D_006F7790);
                if (strcmp("", (const char *)&area) == 0)
                    func_0038DAC8(self->model, self->sa[j], 8);
                else
                    func_0038F5D4(self->model, self->sa[j], 1.0f);
            }
        } else {
            func_0038DAC8(self->model, self->sa[j], 8);
        }
    }
}
