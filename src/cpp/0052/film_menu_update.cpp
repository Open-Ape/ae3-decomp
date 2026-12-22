#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

extern "C" void func_0035AB88(struct Name *, const char *);

struct Name {
    u128 a, b;

    Name() {}
    Name(const char *text) { func_0035AB88(this, text); }
    char *text() { return (char *)this; }
};

/* The layouts and field names are inferred from field accesses. */
struct Panel {
    void *model;
    u8 pad04[0x1C];
    s32 playing;
    bool visible;
    bool looping;
    f32 frame;
    f32 speed;
    f32 last;
    u8 pad34[0x2C];
};

struct Picture;
struct FilmMenu;

extern "C" {
extern f32 D_00635488;
extern bool D_00647930;
extern s32 D_00649910;
extern u8 D_00699D38[];
extern const Name D_006EFB60, D_006EFB80, D_006EFBA0, D_006EFBC0, D_006EFBE0, D_006EFC00;
extern const Name D_006EFC20, D_006EFC40, D_006EFC60, D_006EFC80, D_006EFCA0;
extern const char D_006EFCC0[], D_006EFCD0[], D_006EFCD8[], D_006EFCF8[], D_006EFD10[], D_006EFD28[], D_006EFD38[];
int snprintf(char *, u32, const char *, ...);
char *strrchr(const char *, int);
s32 func_001E497C(void *);
void func_001E4A64(void *, s32, f32, f32, f32, f32, f32);
void func_001E4BC4(void *, s32, f32, f32, f32, f32, f32);
void func_001E744C(void *, s32);
void func_001E7464(void *, s32);
void func_001E7484(void *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, u128);
#else
void func_001E7614(void *, u128, s32);
#endif
s32 func_001E85CC(const char *, const char *);
void func_00202DE8(f32, f32);
const char *func_00207F78();
void *func_002716BC();
void func_002B4490(Panel *);
void func_002B5508(Panel *);
s32 func_002B55C0(Panel *);
void func_002B5774(Picture *, const char *, const char *);
void func_002B592C(Picture *, const char *);
void func_002B5AB0(Picture *);
void func_0035C4D0(void *, s32);
s32 func_00362178(const Name &);
void *func_003704E8(s32);
s32 func_0037052C(s32);
void func_00371424(void *, const Name &, s32);
s32 func_0038AA78(void *, s32);
void func_0038F560(Panel *, f32);
void func_00527EA8(FilmMenu *);
void func_00527054(FilmMenu *self);
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low float words in pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* A picture keeps its settings so that they can be applied again after a new one is loaded. */
struct Picture {
    u128 position, scale;
    char text[32];
    s32 handle;
    f32 value;
    bool f48, f49, f4A, visible, f4C, f4D;
};

struct FilmMenu {
    u8 pad00[5];
    bool active;
    u8 pad06[0x12];
    bool cleared;
    bool failed;
    s32 state;
    f32 timer;
    u8 pad24[4];
    Panel panel[4];
    u8 pad1A8[8];
    Picture picture;
    u8 pad200[0x40];
    s32 sound;
};

static inline void enable(void *flags, const Name &name)
{
    /* matching device: set the value argument before the name argument. */
    register s32 on asm("a2") = 1;
    func_00371424(flags, name, on);
}

static inline void setPosition(FilmMenu *self, u128 v)
{
    self->picture.position = v;
    if ((u8)func_0037052C(self->picture.handle))
#ifdef VERSION_SCPS_15096
        func_001E7614(func_003704E8(self->picture.handle), v);
#else
        func_001E7614(func_003704E8(self->picture.handle), v, 0);
#endif
}

static inline void set48(FilmMenu *self, bool on)
{
    self->picture.f48 = on;
    if ((u8)func_0037052C(self->picture.handle))
        func_001E744C(func_003704E8(self->picture.handle), on);
}

static inline void set49(FilmMenu *self, bool on)
{
    self->picture.f49 = on;
    if ((u8)func_0037052C(self->picture.handle))
        func_001E7484(func_003704E8(self->picture.handle), on);
}

static inline void set4D(FilmMenu *self, bool on)
{
    self->picture.f4D = on;
    if ((u8)func_0037052C(self->picture.handle))
        func_001E7464(func_003704E8(self->picture.handle), on);
}

/* Shows the picture at full level. */
static inline void showOn(FilmMenu *self)
{
    self->picture.visible = true;
    if ((u8)func_0037052C(self->picture.handle)) {
        void *picture = func_003704E8(self->picture.handle);
        /* matching device: set a1 before the picture goes into a0. */
        register s32 channel asm("a1") = 2;
        func_001E4BC4(picture, channel, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
        /* matching device: separate the two sets of outgoing arguments. */
        asm("");
        func_001E4A64(picture, 2, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f);
        /* matching device: keep both constants live through the second call. */
        asm("" :: "f"(0.0f), "f"(1.0f));
    }
}

/* Hides the picture. */
static inline void showOff(FilmMenu *self)
{
    self->picture.visible = false;
    if ((u8)func_0037052C(self->picture.handle)) {
        void *picture = func_003704E8(self->picture.handle);
        func_001E4BC4(picture, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        func_001E4A64(picture, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
}

/* Advances the film menu: opens the panels, plays the picture and leaves when it ends. */
void func_00527054(FilmMenu *self)
{
    if (!self->active)
        return;
    func_00202DE8(0.4f, 0.33f);
    void *manager = D_00699D38;
    switch (self->state) {
    case 0:
        if (func_0038AA78(manager, 0) == 5) {
            func_00362178(Name(D_006EFB60));
            self->panel[3].visible = false;
            self->state = 1;
            self->timer = 0.5f;
        }
        break;
    case 1:
        self->timer -= D_00635488;
        if (self->timer < 0.0f) {
            self->panel[1].playing = 1;
            self->panel[1].last = 60.0f;
            self->state = 2;
            self->panel[1].looping = false;
        }
        break;
    case 2:
        if (self->panel[1].frame > 30.0f) {
            func_00362178(Name(D_006EFB80));
            func_0038F560(&self->panel[0], 0.0f);
            self->panel[0].visible = true;
            self->state = 3;
        }
        break;
    case 3:
        if (func_002B55C0(&self->panel[1])) {
            self->sound = func_00362178(Name(D_006EFBA0));
            Name file;
            snprintf(file.text(), sizeof(file), D_006EFCC0, func_00207F78());
            if (func_001E85CC(D_006EFCD0, file.text())) {
                func_002B5774(&self->picture, D_006EFCD0, file.text());
            } else {
                char message[128];
                snprintf(message, sizeof(message), D_006EFCD8, file.text());
                func_002B592C(&self->picture, message);
            }
            setPosition(self, Pack(256.0f, 320.0f, 1.0f, 1.0f));
            set49(self, true);
            set48(self, true);
            set4D(self, true);
            showOn(self);
            func_0038F560(&self->panel[3], 1.0f);
            func_00362178(Name(D_006EFBC0));
            self->state = 4;
            self->timer = 20.0f;
        }
        break;
    case 4: {
        bool done = false;
        self->timer -= D_00635488;
        if (self->timer < 0.0f) {
            done = true;
        } else if (self->timer < 19.0f) {
            self->panel[3].visible = true;
            done = func_0038AA78(manager, 0) == 5;
        }
        if (done) {
            func_00362178(Name(D_006EFBE0));
            func_00362178(Name(D_006EFC00));
            showOff(self);
            func_002B5AB0(&self->picture);
            func_0038F560(&self->panel[0], 2.0f);
            self->panel[3].visible = false;
            self->panel[1].playing = 1;
            self->panel[1].last = 85.0f;
            self->state = 5;
            self->panel[1].looping = false;
        }
        break;
    }
    case 5:
        if (func_002B55C0(&self->panel[1])) {
            if ((u8)func_0037052C(self->sound))
                func_0035C4D0(func_003704E8(self->sound), 1);
            self->state = 6;
            self->timer = 0.5f;
        }
        break;
    case 6:
        self->timer -= D_00635488;
        if (self->timer < 0.0f) {
            self->panel[2].playing = 1;
            self->state = 7;
        }
        break;
    case 7:
        if (func_002B55C0(&self->panel[2])) {
            if (D_00649910 == 0)
                func_00362178(Name(D_006EFC20));
            else
                func_00362178(Name(D_006EFC40));
            func_00362178(Name(D_006EFC60));
#ifdef VERSION_SCPS_15096
            const char *demo = D_006EFCF8;
#else
            const char *demo = D_00647930 ? D_006EFCF8 : D_006EFD10;
#endif
            func_002B5774(&self->picture, D_006EFCD0, demo);
            set4D(self, false);
            setPosition(self, Pack(48.0f, 200.0f, 1.0f, 1.0f));
            set48(self, false);
            showOn(self);
            self->state = 8;
        }
        break;
    case 8:
        if ((u8)func_001E497C(func_003704E8(self->picture.handle))) {
            func_00362178(Name(D_006EFC80));
            func_002B4490(&self->panel[3]);
            func_002B4490(&self->panel[2]);
            func_002B4490(&self->panel[1]);
            func_002B4490(&self->panel[0]);
            self->state = 10;
        }
        break;
    case 9:
        if (func_002B55C0(&self->panel[2])) {
            func_002B5774(&self->picture, D_006EFCD0, self->failed ? D_006EFD28 : D_006EFD38);
            setPosition(self, Pack(48.0f, 200.0f, 1.0f, 1.0f));
            set4D(self, false);
            set48(self, false);
            showOn(self);
            self->state = 8;
        }
        break;
    case 10:
        if (self->cleared && !self->failed) {
            Name file;
            snprintf(file.text(), sizeof(file), D_006EFCC0, func_00207F78());
            char *tail = strrchr(file.text(), '_');
            if (tail)
                *tail = 0;
            void *flags = func_002716BC();
            enable(flags, Name(file.text()));
            enable(func_002716BC(), Name(D_006EFCA0));
        }
        set48(self, true);
        func_00527EA8(self);
        self->active = false;
        break;
    }
    func_002B5508(&self->panel[0]);
    func_002B5508(&self->panel[1]);
    func_002B5508(&self->panel[2]);
    func_002B5508(&self->panel[3]);
}
