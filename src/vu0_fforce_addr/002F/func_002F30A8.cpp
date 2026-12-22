/* matching device: -mvu0-use-vf1-vf31 for the vectors and -fforce-addr for the floating constants. */
/* The main step function of the "apefist" minigame. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the homogeneous row and unit basis. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4sf xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip; the halves are float vectors. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

struct Vec4;

/* A lane of a vector: the read shifts it down. */
struct ElemRef {
    Vec4 *p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    f32 read(s32 shift) const;
    operator f32() const { return read(i * 4); }
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline f32 ElemRef::read(s32 shift) const
{
    u128 t;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(shift), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Step;
struct Name {
    s128 a, b;
};
struct Pad {
    u8 pad[0x10];
};
struct Buttons {
    s32 held;
    u8 pad4[0x14];
};
/* A menu: up to 32 animated layers. */
struct Layers {
    s32 group[32];
    s32 state[32];
    s32 flags[32];
    s32 index[32];
    f32 scale[32];
    f32 time[32];
    f32 next[32];
    f32 end[32];
    s32 a[32];
    s32 b[32];
    void setState(s32 i, s32 v) { state[i] = v; }
    void setTime(s32 i, f32 v) { time[i] = v; }
};
struct Menu {
    s32 key;
    Layers layers;
    s32 pad504;
};
struct Snd {
    u8 pad0[0x10];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[0x44 - 0x3C];
    bool f44;
};
/* A playing field: its model and where it stands. */
struct Field {
    char name[0x40];
    s32 id;
    Vec4 position;
    Vec4 rotation;
    f32 size;
};
/* A camera move between two points and the demo scenes that use it. */
struct Shot {
    s32 field, unk4, unk8;
    f32 speed;
    Vec4 view[2];
    const char *scenes[4];
};
struct Character {
    u8 pad[0x88];
};
extern "C" {
void func_002F7AD0(void *) throw();
void func_002F124C(void *) throw();
}
/* One of the two fighters. */
struct Fighter {
    virtual ~Fighter();
    virtual void init(s32 side, s32 model, Character *character, Field *field);
    u8 pad4[0x244 - 4];
    f32 life;
    u8 pad248[0x290 - 0x248];
    Fighter *opponent;
    void setLife(f32 v)
    {
        if (v < 0.0f)
            v = 0.0f;
        /* matching device: one more use of the clamped value gives it the first float register. */
        __asm__("" : "+f"(v));
        life = v;
    }
};
// The storage of the two kinds of fighter; the constructors are not part of this file.
struct Player {
    u8 pad[0x2D80];
    Player() { func_002F7AD0(this); }
};
struct Computer {
    u8 pad[0x2D70];
    Computer() { func_002F124C(this); }
};
struct Sub {
    s32 f4;
    u8 pad8[0x74 - 8];
    u32 color[4];
    u8 pad84;
    u8 f85;
};
struct Sprite {
    s32 f0;
    Sub sub;
};
struct Mode {
    s32 players;
};
struct Obj {
    u8 pad0[0x23C];
    Menu menu;
    Menu arrows;
    u8 padC4C[0xC50 - 0xC4C];
    v4si eye;
    v4si target;
    u8 padC70[0xCA0 - 0xC70];
    s32 keys[2];
    s32 models[2];
    Fighter *fighters[2];
    s32 monitors[2];
    void *loader;
    Mode *mode;
    u8 padCC8[8];
    Matrix place;
    u8 padD10[0xD20 - 0xD10];
    s32 fD20;
    u8 padD24[4];
    s32 needed;
    s32 wins[2];
    s32 characters[2];
    s32 stage;
    s32 loaded;
    s32 fD44;
    s32 shot;
    s32 page;
    s32 finished;
    Snd *snd;
    u8 padD58[4];
    Sprite *sprite;
    u8 padD60[0xE34 - 0xD60];
    s32 monitor;
    void Round(Step *) __asm__("func_002F4BBC");
};
typedef void (Obj::*Handler)(Step *);

extern "C" {
extern s32 D_00695450[];
extern f32 D_00695458[];
extern Field D_00695470[5];
extern s32 D_006956F0[];
extern Shot D_00695720[3];
extern Character D_006957E0[];
extern s32 D_00635470;
extern Buttons D_006496F8[];
extern u8 D_00698E48[];
extern u8 D_00649910[];
extern Pad D_00699D38[];
extern void *D_0064943C;
extern const Name D_007020A0;
extern const Name D_007020C0;
/* matching device: several prototypes below differ from the definitions elsewhere. func_00288684, func_002885D8,
   func_0025B758 and func_002F302C take the arguments that the calls here pass, func_00371424, func_001E8BE8 and
   func_00554F84 take the name or handler as a class passed by address, vectors are s128/u128, flags are s32 or bool,
   func_0038AA78 returns a pointer and func_003704E8 returns the object's address. */
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
s32 func_0025B758(Obj *, const char *);
void func_0025B844(Obj *);
void *func_00554F84(Obj *, const char *, Handler, s32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
s32 func_002885D8(s32, const char *);
s32 func_00288684(s32, const char *);
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_002889A8(Sprite *, f32, f32, f32, f32);
void func_00288BD4(Sprite *, s32, s32);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
void func_0028EA44(Menu *);
void func_0028ED00(Menu *);
s32 func_0036F508(void *, s32, s32);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001F0268(void *);
s32 func_001E8BE8(const char *, const char *, const Name &);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_001E7510(void *, s128);
void func_00362D14(s32, s32);
void func_00362C1C(s32);
s32 func_00362A4C(const char *, s32);
void func_00362C94(s32);
void func_00362DA4(s32, f32);
/* matching device: throw() here and on func_002540E4 keeps exception tables out of the function. */
Name func_0035AB88(const char *) throw();
s32 func_00362178(const Name &);
void *func_002716BC();
s32 func_003713F8(void *, const Name &);
void func_00371424(void *, const Name &, s32);
void func_0026FAC0(void *, s32);
void func_0025D738(void *, s32);
void func_00267658();
void *func_00281870();
void func_002819B0(void *, Name *);
void func_002818B8(void *, Name *);
void *func_0038AA78(Pad *, s32);
void func_0025AB24(void *, f32, f32);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
void func_0026CE64(f32);
void func_0026CDE0(f32);
s32 func_0026CC60();
void func_002540E4(void *, u128, u128, u128, f32) throw();
void func_002F302C(Obj *, s32);
void func_002F3040(Obj *);
void func_002F2EAC(Obj *, s32);
void func_002F2F78(Obj *);
void func_002F2DBC(Obj *, u8);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_002F30A8(Obj *self, Step *step);
}

struct Vector {
    v4sf value;
    Vector(v4sf v) : value(v) {}
    ~Vector() {}
    operator u128() const { return (u128)value; }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Translate(Vec4 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t.q, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[3].q = Q(w);
    m.r[1].q = r1;
    m.r[0].q = Q(r0);
    m.r[2].q = Q(r2);
    return Matrix(m);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline bool Equal(s128 a, s128 b)
{
    u64 mask = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("sltiu %0,%1,1" : "=r"(result) : "r"(mask));
    return result;
}
static inline bool operator==(const Name &a, const Name &b)
{
    return Equal(a.a, b.a) && Equal(a.b, b.b);
}
static inline bool operator!=(const Name &a, const Name &b)
{
    return !(a == b);
}

static inline s32 Held(s32 held, s32 mask)
{
    return held & mask;
}

static inline bool IsLocked(u8 value)
{
    return value != 1;
}
static inline void Unlock(const char *key)
{
    func_00371424(func_002716BC(), func_0035AB88(key), 1);
}

// Replaces the background music without starting it.
static inline void Close(Snd *s)
{
    if ((u8)func_0037052C(s->handle)) {
        func_00362D14(s->handle, 0);
        func_00362C1C(s->handle);
        s->name = func_0035AB88("");
    }
}

static inline void Load(Snd *s, const char *bgm)
{
    Close(s);
    s->playing = 0;
    s->f44 = 0;
    s->name = func_0035AB88(bgm);
    s->handle = func_00362A4C(bgm, 1);
    s->volume = 1.0f;
}

static inline void SetView(Obj *self, const Vec4 &eye, const Vec4 &target)
{
    self->eye = (v4si)eye.q;
    self->target = (v4si)target.q;
}

static inline void Start(Snd *s)
{
    func_00362C94(s->handle);
    func_00362DA4(s->handle, s->volume);
    s->playing = 1;
}

static inline void Drop(const s32 &monitor)
{
    if ((u8)func_0037052C(monitor)) {
        func_001F0268(func_003704E8(monitor));
    }
}

// Replaces the monitor by the one for the current page of the current scene.
static inline void Show(Obj *self)
{
    Drop(self->monitor);
    self->monitor =
        func_001E8BE8("monitor", D_00695720[self->shot].scenes[self->page], func_0035AB88("minigame_manual"));
    func_001E744C(func_003704E8(self->monitor), 1);
    func_001E7484(func_003704E8(self->monitor), 1);
    func_001E7490(func_003704E8(self->monitor), 0);
    func_001E7510(func_003704E8(self->monitor), MakeVec4(0.125f, 0.2f, 0.0f, 1.0f));
}

void func_002F30A8(Obj *self, Step *step)
{
    switch (func_0025B1E0(step)) {
    case 0:
        self->finished = 0;
        self->needed = D_00695450[func_003713F8(func_002716BC(), func_0035AB88("apefist_round"))];
        self->wins[0] = 0;
        self->wins[1] = 0;
        self->fD20 = 0;
        if (self->mode->players == 1) {
            self->characters[0] = 2;
            self->characters[1] = 3;
            self->stage = D_006956F0[3];
        } else {
            self->stage = func_0036F508(D_00698E48, 0, 4);
            // Holding a shoulder button selects the stage.
            if (D_00635470 == 0) {
                for (s32 i = 0; i < self->mode->players; i++) {
                    s32 held = D_006496F8[i].held;
                    bool first = Held(held, 0x400) != 0;

                    if (first && Held(held, 0x800)) {
                        self->stage = 4;
                        break;
                    }
                    s32 second = held & 0x800;
                    if (first) {
                        self->stage = 0;
                        break;
                    }
                    if (second) {
                        self->stage = 1;
                        break;
                    }
                    if (Held(held, 0x2000)) {
                        self->stage = 2;
                        break;
                    }
                    if (Held(held, 0x4000)) {
                        self->stage = 3;
                        break;
                    }
                }
            }
            self->characters[0] = 0;
            self->characters[1] = 1;
        }
        func_00288498(2, 0x40, 0);
        func_00288498(3, 0x40, 2);
        func_00288498(4, 0x40, 0);
        func_002885D8(3, "menu_back");
        func_0028E758(&self->menu, 0, 3, "/minigame/apefist/static", "ui", "af_gauge");
        self->menu.layers.state[0] = 0;
        func_0028E96C(&self->menu, 1, 0, "play1_black");
        func_0028E96C(&self->menu, 2, 0, "play2_black");
        func_0028E96C(&self->menu, 3, 0, "play1_gray");
        func_0028E96C(&self->menu, 4, 0, "play2_gray");
        func_0028E96C(&self->menu, 5, 0, "play_2p");
        self->menu.layers.setTime(5, 0.0f);
        func_0028E96C(&self->menu, 6, 0, "figure_center_01");
        self->menu.layers.setTime(6, 9.0f);
        func_0028E96C(&self->menu, 7, 0, "figure_center_02");
        self->menu.layers.setTime(7, 9.0f);
        func_0028E96C(&self->menu, 8, 0, "figure_sl_01");
        self->menu.layers.setTime(8, 0.0f);
        func_0028E96C(&self->menu, 9, 0, "figure_sl_02");
        self->menu.layers.setTime(9, 0.0f);
        func_0028E96C(&self->menu, 10, 0, "win_l");
        func_0028E96C(&self->menu, 11, 0, "figure_sr_01");
        self->menu.layers.setTime(11, 0.0f);
        func_0028E96C(&self->menu, 12, 0, "figure_sr_02");
        self->menu.layers.setTime(12, 0.0f);
        func_0028E96C(&self->menu, 13, 0, "win_r");
        func_0028E96C(&self->menu, 14, 0, "hel_1p_1");
        self->menu.layers.setTime(14, 0.0f);
        func_0028E96C(&self->menu, 15, 0, "hel_1p_2");
        self->menu.layers.setTime(15, 0.0f);
        func_0028E96C(&self->menu, 16, 0, "hel_2p_1");
        self->menu.layers.setTime(16, 0.0f);
        func_0028E96C(&self->menu, 17, 0, "hel_2p_2");
        self->menu.layers.setTime(17, 0.0f);
        func_0028E96C(&self->menu, 18, 0, "name_1p");
        self->menu.layers.setTime(18, 0.0f);
        func_0028E96C(&self->menu, 19, 0, "name_2p");
        self->menu.layers.setTime(19, 0.0f);
        func_0028E758(&self->menu, 20, 3, "/minigame/apefist/static", "ui", "af_redy_go");
        self->menu.layers.state[20] = 4;
        func_0028E758(&self->menu, 21, 3, "/minigame/apefist/static", "ui", "af_ko");
        self->menu.layers.state[21] = 4;
        func_0028E758(&self->menu, 22, 3, "/minigame/apefist/static", "ui", "af_win");
        self->menu.layers.state[22] = 4;
        func_0028E758(&self->menu, 23, 3, "/minigame/apefist/static", "ui", "af_replay");
        self->menu.layers.state[23] = 4;
        func_0028E758(&self->menu, 24, 3, "/minigame/apefist/static", "ui", "af_gameover");
        self->menu.layers.state[24] = 4;
        func_0028E758(&self->menu, 28, 3, "/minigame/apefist/static", "ui", "timeup");
        self->menu.layers.state[28] = 4;
        func_0028E758(&self->menu, 29, 2, "/minigame/apefist/static", "ui", "textbox_l");
        self->menu.layers.state[29] = 4;
        func_0028E758(&self->menu, 30, 2, "/minigame/apefist/static", "ui", "textbox_s");
        self->menu.layers.state[30] = 4;
        func_0028E758(&self->menu, 25, 2, "/minigame/apefist/static", "ui", "ui_botan01");
        self->menu.layers.state[25] = 4;
        self->menu.layers.flags[25] |= 0x10;
        func_0028E758(&self->menu, 26, 2, "/minigame/apefist/static", "ui", "ui_botan02");
        self->menu.layers.state[26] = 4;
        self->menu.layers.flags[26] |= 0x10;
        func_0028E758(&self->arrows, 0, 2, "/minigame/apefist/static", "ui", "af_arrow");
        self->arrows.layers.state[0] = 2;
        func_0028E96C(&self->arrows, 1, 0, "arrowLeft2");
        self->arrows.layers.state[1] = 4;
        func_0028E96C(&self->arrows, 2, 0, "arrowLeft3");
        self->arrows.layers.state[2] = 4;
        func_0028E96C(&self->arrows, 3, 0, "arrowRight2");
        self->arrows.layers.state[3] = 4;
        func_0028E96C(&self->arrows, 4, 0, "arrowRight3");
        self->arrows.layers.state[4] = 4;
        if (self->mode->players == 1) {
            self->shot = 0;
            func_0025B2AC(step);
            func_0025B208(step, 4, 0);
            break;
        }
        self->shot = -1;
        func_0025B2AC(step);
        /* fall through */
    case 1:
        func_002F302C(self, -1);
        func_0025B2AC(step);
        break;
    case 2: {
        func_002F3040(self);
        /* matching device: keep the X lane shift across the rotation calls. */
        s32 shift = 0;
        /* matching device: the Z lane index is a variable, so its shift is computed. */
        s32 zIndex = 2;
        self->place = Translate(D_00695470[self->stage].position);
        self->place = self->place * RotY(D_00695470[self->stage].rotation[1]) *
                      RotX(D_00695470[self->stage].rotation[0].read(shift)) * RotZ(D_00695470[self->stage].rotation[zIndex]);
        self->eye = (v4si)MakeVec4(0.0f, 7.0f, 30.0f, 1.0f);
        self->target = (v4si)MakeVec4(0.0f, 7.0f, 0.0f, 1.0f);
        self->fighters[0] = (Fighter *)new Player;
        if (self->mode->players == 1) {
            self->fighters[1] = (Fighter *)new Computer;
            self->menu.layers.setTime(5, 1.0f);
        } else {
            self->fighters[1] = (Fighter *)new Player;
            self->menu.layers.setTime(5, 0.0f);
        }
        self->fighters[0]->init(0, self->models[0], &D_006957E0[self->characters[0]], &D_00695470[self->stage]);
        self->fighters[1]->init(1, self->models[1], &D_006957E0[self->characters[1]], &D_00695470[self->stage]);
        self->fighters[0]->opponent = self->fighters[1];
        self->fighters[1]->opponent = self->fighters[0];
        {
            f32 life = D_00695458[func_003713F8(func_002716BC(), func_0035AB88("apefist_life"))];

            self->fighters[0]->setLife(life);
            self->fighters[1]->life = life >? 0.0f;
        }
        func_002F2DBC(self, 1);
        for (s32 i = 0; i < 20; i++) {
            self->menu.layers.setState(i, 0);
        }
        self->menu.layers.state[20] = 4;
        self->menu.layers.state[21] = 4;
        self->menu.layers.state[22] = 4;
        self->menu.layers.state[23] = 4;
        self->menu.layers.state[24] = 4;
        func_00554F84(self, "ApeFistRound", &Obj::Round, 0x10);
        func_0025B2AC(step);
        break;
    }
    case 3:
        if (func_0025B758(self, "ApeFistRound")) {
            break;
        }
        delete self->fighters[0];
        delete self->fighters[1];
        self->fighters[0] = 0;
        self->fighters[1] = 0;
        if (self->wins[0] >= self->needed || self->wins[1] >= self->needed) {
            if (self->mode->players == 1) {
                if (self->wins[0] >= self->needed && self->characters[1] == 11) {
                    u8 value = func_003713F8(func_002716BC(), func_0035AB88("apefist_clear"));

                    if (IsLocked(value)) {
                        func_0026FAC0(D_00649910, 1000);
                        Unlock("apefist_clear");
                    } else {
                        func_0026FAC0(D_00649910, 1000);
                    }
                    self->shot = 2;
                    self->finished = 1;
                    func_0025B284(step, 13);
                    func_0025B208(step, 4, 0);
                } else if (self->wins[1] >= self->needed) {
                    self->finished = 1;
                    func_0025B284(step, 13);
                } else {
                    if (self->models[1]) {
                        func_0025D738(self->loader, self->keys[1]);
                        self->models[1] = 0;
                    }
                    self->wins[0] = 0;
                    self->wins[1] = 0;
                    self->characters[1]++;
                    self->stage = D_006956F0[self->characters[1]];
                    func_0025B284(step, 1);
                    if (self->stage == 4) {
                        self->shot = 1;
                        func_0025B208(step, 4, 0);
                    }
                }
            } else {
                self->finished = 1;
                func_0025B284(step, 13);
            }
        } else {
            func_0025B284(step, 1);
        }
        break;
    case 4: {
        const char *bgm = "s_28";
        Name name = self->snd->name;

        if (name != func_0035AB88(bgm)) {
            Load(self->snd, bgm);
        }
        func_002F2EAC(self, D_00695720[self->shot].field);
        func_0025B2AC(step);
        break;
    }
    case 5: {
        func_002F2F78(self);
        {
            s32 image = func_00288684(3, "menu_back");

            self->sprite = func_002886C0(3);
            func_00288AB0(self->sprite, image, -1, -1);
        }
        self->sprite->sub.f85 = 4;
        func_002889A8(self->sprite, 0.0f, 0.0f, 1.0f, 1.0f);
        {
            Sprite *sprite = self->sprite;

            sprite->sub.color[0] = 0x40000000;
            sprite->sub.color[1] = 0x40000000;
            sprite->sub.color[2] = 0x40000000;
            sprite->sub.color[3] = 0x40000000;
            sprite->sub.f4 &= ~2;
            func_00288BD4(sprite, 0, 1);
        }
        func_002F2DBC(self, 0);
        for (s32 i = 0; i < 20; i++) {
            self->menu.layers.setState(i, 4);
        }
        self->menu.layers.state[20] = 4;
        self->menu.layers.state[21] = 4;
        self->menu.layers.state[22] = 4;
        self->menu.layers.state[23] = 4;
        self->menu.layers.state[24] = 4;
        self->page = 0;
        SetView(self, D_00695720[self->shot].view[0], D_00695720[self->shot].view[1]);
        {
            /* matching device: read the camera before the vector math. */
            void *camera = D_0064943C;
            v4sf up = __builtin_mips5900_vsub(13, vz, vz, up);
            up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
            v4sf zero = __builtin_mips5900_vsub(15, vz, vz, zero);
            v4sf down = __builtin_mips5900_vsub(15, zero, up, zero);

            func_002540E4(camera, (u128)self->eye, (u128)self->target, Vector(down), 0.0f);
        }
        Show(self);
        self->menu.layers.state[25] = 1;
        Start(self->snd);
        func_0025B2AC(step);
        if (D_00695720[self->shot].unk4 == 0) {
            func_0025B208(step, 8, 0);
        } else {
            func_0025B208(step, 10, 0);
        }
        break;
    }
    case 6:
        if ((s32)func_0038AA78(&D_00699D38[0], 0) == 5 || (s32)func_0038AA78(&D_00699D38[0], 0) == 9) {
            self->page++;
            func_00362178(func_0035AB88("COM3_NSYS_OK"));
            if (D_00695720[self->shot].scenes[self->page]) {
                Show(self);
            } else {
                self->menu.layers.state[25] = -1;
                func_0025B2AC(step);
                if (D_00695720[self->shot].unk8 == 0) {
                    func_0025B208(step, 9, 0);
                } else {
                    func_0025B208(step, 11, 0);
                }
                if (D_00695720[self->shot].speed >= 0.0f) {
                    func_0025AB24(self->snd, 0.0f, D_00695720[self->shot].speed);
                }
            }
        }
        break;
    case 7:
        if (D_00695720[self->shot].field == 0) {
            Load(self->snd, "m_4");
        }
        func_00288BD4(self->sprite, 9, 1);
        Drop(self->monitor);
        func_0025B2E0(step);
        break;
    case 8:
        func_0026CD6C(0.25f);
        func_0025B284(step, 12);
        break;
    case 9:
        func_0026CCF0(0.25f);
        func_0025B284(step, 12);
        break;
    case 10:
        func_0026CE64(0.5f);
        func_0025B284(step, 12);
        break;
    case 11:
        func_0026CDE0(0.5f);
        func_0025B284(step, 12);
        break;
    case 12:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 13:
        for (s32 i = 0; i < 2; i++) {
            Drop(self->monitors[i]);
        }
        for (s32 i = 0; i < 2; i++) {
            if (self->models[i]) {
                func_0025D738(self->loader, self->keys[i]);
            }
            delete self->fighters[i];
        }
        func_0028EA44(&self->menu);
        func_0028EA44(&self->arrows);
        if (self->fD44) {
            func_00267658();
            {
                Name name;
                self->loaded = -1;
                name = D_007020A0;

                func_002819B0(func_00281870(), &name);
            }
            {
                Name name = D_007020C0;

                func_002818B8(func_00281870(), &name);
            }
        }
        func_00288530(2);
        func_00288530(3);
        func_00288530(4);
        func_0025B844(self);
        return;
    }

    func_0028ED00(&self->menu);
    func_0028ED00(&self->arrows);
}
