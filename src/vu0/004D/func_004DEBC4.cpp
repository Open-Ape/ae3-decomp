/* Game-over screen: builds the apes and the menu, moves the camera, then fades out. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
/* matching device: vf0 supplies (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name { s128 part[2]; };
/* matching device: a name passed by value; the separate type gives it its own stack slot. */
struct Key { u128 part[2]; };
struct Matrix { s128 row[4]; };
struct Handle { char id[4]; };
struct Scene;
struct State;
typedef void (Scene::*Step)(State *);

/* Layout inferred from the direct accesses; the allocation is 0x180 bytes. */
struct Model {
    u8 pad[0x100];
    f32 frame;
    u8 pad104[0x72];
    u8 looping;
    u8 pad177[9];
};

/* matching device: the union makes the pointer load alias the name copy, so the load stays after it. */
union ModelSlot { Model *model; char bytes[4]; };

struct Sprite {
    s32 id;
    u32 flags;
    f32 x, y;
    u8 pad10[0x64];
    u32 color[4];
};

struct Part {
    u8 pad[0x30];
    bool hidden;
};

struct Dialog {
    bool shown, open;
    virtual ~Dialog();
    virtual void update();
    virtual void draw();
};

struct Menu {
    u8 pad[0x84];
    s32 modes[4];
};

struct Scene {
    u8 pad000[0x238];
    Menu menu;
    u8 pad2CC[0x744 - 0x2CC];
    f32 duration;
    u8 pad748[8];
    s128 position, focus, goal, goalFocus;
    u8 pad790[0x20];
    ModelSlot slots[4];
    u8 pad7C0[0x10];
    Handle lamps[4];
    f32 angles[4];
    s128 targets[4];
    Dialog *dialog;
    f32 timer, fade, fadeSpeed;
    bool fading, active;
    u8 pad842[2];
    Sprite *shade;
    f32 alpha;
    s32 voice;

    /* matching device: declared as a member so that its member pointer is passed; the definition is a free function. */
    void moveCamera(State *) asm("func_004DF8EC");
};

extern "C" {
extern f32 D_00635488;
/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline bool isDemo() { return D_006354CC == 1; }
#else
extern u8 D_00647930;
static inline bool isDemo() { return D_00647930; }
#endif
extern s32 D_00649910;
extern u8 D_00698E48[], D_00699D38[];
extern const char D_006E0450[], D_006E0460[];
extern const char D_006E04B8[], D_006E04C8[], D_006E04D8[], D_006E04E8[];
extern const char D_006E0508[], D_006E0520[], D_006E0538[], D_006E0550[];
extern const char D_006E0578[], D_006E0590[], D_006E05B0[], D_006E05C8[], D_006E05E0[];
extern const Name D_006E0610, D_006E0630, D_006E0650, D_006E0670, D_006E0690, D_006E06B0, D_006E06D0, D_006E06F0;
extern const Name D_006E0720, D_006E0740;
extern const char D_006E0760[], D_006E0768[], D_006E0778[], D_006E0780[], D_006E0790[], D_006E0798[];
extern const char D_006E07A8[], D_006E07B8[], D_006E07C8[], D_006E07D8[], D_006E07E8[], D_006E07F8[];

void func_0015DF6C(void *, Matrix *);
void *func_001652A8(Handle *);
/* matching device: the name is passed by value and the handle returned by value; the definition spells both as pointers. */
Handle func_00165578(Key, s128);
s32 func_0025B1E0(void *);
void func_0025B208(State *, s32, s32);
void func_0025B284(void *, s32);
void func_0025B2AC(State *);
void func_0025B2E0(State *);
/* matching device: the definition does not name the second argument. */
void *func_0025B758(Scene *, const char *);
void func_0025B844(Scene *);
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void func_00275688(Model *, s32, const Name &, s128, s128, const Name &, const Name &);
/* matching device: the name is a reference here and a word in the definition. */
void func_00275DD8(Model *, const Name &);
void func_00276234(Model *, s128 *);
u8 func_00276598(Model *, f32);
s32 func_00276780(Model *, const Name &);
void func_002767F4(Model *);
s32 func_00276B68(Model *, const Name &, u8, u32, f32);
/* matching device: the definition does not name the two name arguments. */
void func_00277138(Model *, const Name &, const Name &);
void func_002773BC(Model *);
f32 func_002773D4(Model *, s32, s32);
Matrix func_00277E6C(Model *, const Name &);
void func_00278014(Model *);
void func_002782D0(Model *);
void func_002782E0(Model *);
void func_00278550(Model *);
/* matching device: typed result and name; the definition uses void pointers. */
Part *func_00280190(void *, const Name &);
/* matching device: the result is only passed on, so a plain pointer is used. */
void *func_00281870(void);
/* matching device: the result is a pointer here and a word in the definition. */
void *func_0028197C(void *, const Name &);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
/* matching device: the definition does not name the second argument. */
s32 func_002885D8(s32, const char *);
Sprite *func_002886C0(s32);
void func_002889A8(Sprite *, f32, f32, f32, f32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
/* matching device: the menu is a pointer here and a word in the definition. */
void func_0028EA44(Menu *);
/* matching device: the third argument is a number here and a pointer in the definition. */
void func_0028EBAC(Menu *, s32, s32, f32);
void func_0028ED00(Menu *);
/* matching device: typed result; the definition returns a quadword pointer. */
Dialog *func_0029BE74(void);
Name func_0035AB88(const char *);
s32 func_00362178(const Name &);
void func_003622A8(s32, u8);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F4D4(void *);
s32 func_0036F508(void *, s32, s32);
s32 func_0037052C(s32);
s32 func_00370660(f32);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 func_0038AA78(void *, s32);
/* matching device: typed name and member pointer, result unused; the definition uses a word and a pair. */
void func_004DFBC8(Scene *, const char *, Step, s32);
f32 func_004DFE5C(Scene *);
void func_004DFEC4(Scene *);
}

/* matching device: one ppacw joins the low words of two floats without a conversion. */
static inline s128 Pack(f32 high, f32 low)
{
    s128 lanes;
    __asm__("ppacw %0,%1,%2" : "=r"(lanes) : "r"(high), "r"(low));
    return lanes;
}

static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = Pack(y, x);
    s128 zw = Pack(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 Forward()
{
    Vec v;
    /* matching device: reserve a VU destination. The two masks replace every lane. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return (s128)v;
}

static inline s128 Scale(s128 a, f32 k) { return (s128)__builtin_mips5900_vmulf(15, (Vec)a, k, (Vec)a); }

static inline void *FindStage(const Name &name) { return func_0028197C(func_00281870(), name); }

/* matching device: the name is copied one half at a time, then passed as a Key. */
static inline Handle MakeLamp(const Name &source, s128 position)
{
    s128 low = source.part[0];
    s128 high = source.part[1];
    Name name;
    name.part[0] = low;
    name.part[1] = high;
    return func_00165578(*(const Key *)&name, position);
}

static inline f32 Random()
{
    return func_0036F4D4(D_00698E48);
}

static inline void SetColor(Sprite *s, u32 c)
{
    s->color[0] = c;
    s->color[1] = c;
    s->color[2] = c;
    s->color[3] = c;
}

static inline void Wait(State *state, f32 seconds) { func_0025B208(state, 0x80000000, func_00370660(seconds)); }

/* matching device: a plain pointer reference, for loads that need no ordering. */
static inline Model *&Ape(Scene *self, s32 i) { return self->slots[i].model; }

extern "C" void func_004DEBC4(Scene *self, State *state)
{
    const char *bodies[4] = {D_006E04B8, D_006E04C8, D_006E04D8, D_006E04E8};
    const char *extras[4] = {D_006E0508, D_006E0520, D_006E0538, D_006E0550};
    const char *hats[2] = {D_006E0578, D_006E0590};
    const char *hands[3] = {D_006E05B0, D_006E05C8, D_006E05E0};
    void *pad = D_00699D38;

    switch (func_0025B1E0(state)) {
    case 0: {
        self->active = 0;
        for (s32 i = 0; i < 3; i++) {
            /* matching device: one variable holds all three rolls. */
            f32 roll;
            roll = Random();
            if (roll < 0.8f) {
                Model *model = new Model;
                func_00275688(model, 0, func_0035AB88(D_006E0760), Vec4(0.0f, 0.0f, 0.0f, 1.0f), Forward(), func_0035AB88(D_006E0768), func_0035AB88(D_006E0778));
                Ape(self, i) = model;
                func_00276780(self->slots[i].model, Name(D_006E0610));
            } else {
                s32 which = func_0036F508(D_00698E48, 0, 4);
                Model *model = new Model;
                func_00275688(model, 0, func_0035AB88(D_006E0760), Vec4(0.0f, 0.0f, 0.0f, 1.0f), Forward(), func_0035AB88(bodies[which]), func_0035AB88(D_006E0778));
                Ape(self, i) = model;
            }
            func_00276780(self->slots[i].model, Name(D_006E0630));
            func_00276780(self->slots[i].model, Name(D_006E0650));
            func_00276780(self->slots[i].model, Name(D_006E0670));
            roll = Random();
            if (roll < 0.9f)
                func_00276780(self->slots[i].model, func_0035AB88(hands[i]));
            else
                func_00276780(self->slots[i].model, func_0035AB88(extras[func_0036F508(D_00698E48, 0, 4)]));
            roll = Random();
            if (roll < 0.1f)
                func_00276780(self->slots[i].model, func_0035AB88(hats[func_0036F508(D_00698E48, 0, 2)]));
            func_00275DD8(self->slots[i].model, Name(D_006E0690));
            func_002773BC(Ape(self, i));
            Model *ape = Ape(self, i);
            ape->looping = 0;
            if (func_00276B68(ape, func_0035AB88(D_006E0780), 1, 0, 0.0f))
                func_002767F4(ape);
            f32 length = func_002773D4(ape, 0, 0);
            Ape(self, i)->frame = length * Random();
            func_00276598(Ape(self, i), -1.5707964f);
            self->angles[i] = i * 1.5707964f + 1.5707964f;
            f32 x = func_0036DA14(self->angles[i]);
            f32 z = func_0036DBF4(self->angles[i]) * 0.5f;
            self->targets[i] = Scale(Vec4(x, 0.0f, z, 0.0f), 18.0f);
            s128 start = Vec4(i * 18.0f + 28.0f, 0.0f, 8.0f, 0.0f);
            func_00276234(Ape(self, i), &start);
            {
                Name to = D_006E06B0;
                Name from = D_006E06D0;
                func_00277138(self->slots[i].model, from, to);
            }
            self->lamps[i] = MakeLamp(D_006E06F0, self->targets[i]);
        }
        /* matching device: the constant is kept in a variable across the menu setup. */
        bool visible = true;
        func_0026CCF0(0.0f);
        self->position = Vec4(0.0f, 7.8f, 8.0f, 0.0f);
        self->focus = Vec4(0.0f, 7.8f, -50.0f, 0.0f);
        func_004DFBC8(self, D_006E0790, &Scene::moveCamera, 0x10);
        const char *group = D_006E0450;
        func_00288498(3, 0x40, 0);
        func_00288498(0x20, 8, 8);
        func_0028E758(&self->menu, 0, 3, D_006E0460, D_006E0798, group);
        self->menu.modes[0] = 0;
        func_0028E96C(&self->menu, 1, 0, group);
        self->menu.modes[1] = 4;
        func_0028E96C(&self->menu, 2, 0, D_006E07B8);
        self->menu.modes[2] = 4;
        func_0028E96C(&self->menu, 3, 0, D_006E07A8);
        self->menu.modes[3] = 4;
        s32 image = func_002885D8(0x20, D_006E07A8);
        self->shade = func_002886C0(0x20);
        self->shade->x = 0.0f;
        self->shade->y = 0.0f;
        func_00288AB0(self->shade, image, -1, -1);
        func_002889A8(self->shade, 0.0f, 0.0f, 1.0f, 1.0f);
        self->alpha = 128.0f;
        SetColor(self->shade, 0);
        self->shade->flags &= ~2;
        func_00288BD4(self->shade, 0, 1);
        void *stage = FindStage(Name(D_006E0720));
        if (D_00649910 == 0) {
            func_00280190(stage, func_0035AB88(D_006E07C8))->hidden = visible;
            func_00280190(stage, func_0035AB88(D_006E07D8))->hidden = 0;
        } else {
            func_00280190(stage, func_0035AB88(D_006E07C8))->hidden = 0;
            func_00280190(stage, func_0035AB88(D_006E07D8))->hidden = visible;
        }
        func_0025B2AC(state);
        Wait(state, 1.0f);
        func_0025B208(state, 10, 0);
        break;
    }
    case 1:
        self->duration = 3.0f;
        self->active = 1;
        self->position = Vec4(0.0f, 7.8f, 8.0f, 0.0f);
        self->focus = Vec4(0.0f, 7.8f, -50.0f, 0.0f);
        self->goal = Vec4(0.0f, 10.0f, 40.0f, 0.0f);
        self->goalFocus = Vec4(0.0f, -10.0f, -50.0f, 0.0f);
        func_0025B284(func_0025B758(self, D_006E0790), 1);
        func_0025B2AC(state);
        Wait(state, 1.0f);
        break;
    case 2: {
        /* matching device: an unused local keeps the retail stack offset of the name. */
        Name spare;
        Name name = func_0035AB88(D_006E07E8);
        self->voice = func_00362178(name);
        func_0025B2AC(state);
        break;
    }
    case 3:
        if (func_0025B1E0(func_0025B758(self, D_006E0790)) == 0) {
            func_0025B284(state, 4);
            Wait(state, 1.0f);
        }
        break;
    case 4:
        self->menu.modes[1] = 1;
        self->menu.modes[2] = 2;
        self->timer = 180.0f;
        func_0025B2AC(state);
        break;
    case 5:
        if (isDemo())
            self->timer -= D_00635488;
        if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 9 || self->timer < 0.0f) {
            if (self->timer >= 0.0f)
                func_00362178(func_0035AB88(D_006E07F8));
            if ((u8)func_0037052C(self->voice))
                func_003622A8(self->voice, 1);
            if (isDemo()) {
                func_0025B284(state, 13);
                func_0025B208(state, 11, 0);
            } else {
                func_0025B2AC(state);
            }
        }
        break;
    case 6:
        SetColor(self->shade, 0);
        self->menu.modes[2] = 4;
        self->alpha = 104.0f;
        self->fade = 1.0f;
        self->fading = 1;
        self->fadeSpeed = -0.14f;
        func_0025B2AC(state);
        break;
    case 7: {
        Menu *menu = &self->menu;
        func_004DFE5C(self);
        func_0028EBAC(menu, 0, 0, self->fade);
        func_0028EBAC(menu, 2, 0, self->fade);
        u32 color = (u32)(self->alpha - self->alpha * self->fade) << 24;
        SetColor(self->shade, color);
        if (!self->fading)
            func_0025B2AC(state);
        break;
    }
    case 8:
        self->dialog = func_0029BE74();
        self->dialog->open = 1;
        func_0025B2AC(state);
        break;
    case 9:
        self->dialog->shown = self->dialog->open;
        self->dialog->update();
        if (self->dialog->open)
            self->dialog->draw();
        if (!self->dialog->open) {
            delete self->dialog;
            self->dialog = 0;
            func_0025B284(state, 13);
            func_0025B208(state, 11, 0);
        }
        break;
    case 10:
        func_0026CD6C(0.25f);
        func_0025B284(state, 12);
        break;
    case 11:
        func_0026CCF0(0.25f);
        func_0025B284(state, 12);
        break;
    case 12:
        if (!func_0026CC60())
            func_0025B2E0(state);
        break;
    case 13:
        func_0028EA44(&self->menu);
        func_00288530(0x20);
        func_00288530(3);
        func_0025B844(self);
        return;
    }

    func_0028ED00(&self->menu);
    func_004DFEC4(self);
    for (s32 i = 0; i < 4; i++) {
        if (Ape(self, i)) {
            func_00278014(Ape(self, i));
            func_002782D0(Ape(self, i));
            func_002782E0(Ape(self, i));
            func_00278550(Ape(self, i));
            Matrix lamp = func_00277E6C(Ape(self, i), Name(D_006E0740));
            func_0015DF6C(func_001652A8(&self->lamps[i]), &lamp);
        }
    }
}
