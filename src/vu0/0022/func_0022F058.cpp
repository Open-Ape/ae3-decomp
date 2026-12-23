/* matching device: enable VU0 operations with -mvu0-use-vf1-vf31. */
#include "common.h"
#include "demo_disc.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 provides the W component for the basis vectors. */
register Vec unit asm("vf0");

/* matching device: plain quadwords. A class with a vector member shares its stack slot with every other type. */
typedef s128 Q;

struct Point;
struct Lane {
    /* matching device: a const member keeps each lane in a stack slot of its own. */
    Point *const p;
    s32 index;
    Lane(Point *p, s32 i) : p(p), index(i) {}
    operator f32() const;
    void operator=(f32) const;
    void set(f32) const;
};
struct Point {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

extern "C" {
u128 func_0044BD80(u128, s32, f32);
f32 func_0044BD5C(u128, s32);
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, index, f);
}

inline void Lane::set(f32 value) const
{
    u128 old = p->q;
    Pair mask, word;
    s32 shift = 16 - index * 4;
    /* matching device: build a mask with only its low word set. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    /* matching device: clear all but the low word before the lane shift. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the value and mask by the same lane count. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    p->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)old, mask), word);
}

struct Matrix {
    Q x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    Matrix &operator=(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};
/* matching device: the constant names are plain data, so the compiler knows they never change. */
struct NameData { s128 lo, hi; };
/* matching device: the text member makes a Name copy conflict with every other memory access. */
struct Name {
    union {
        char text[32];
        struct { s128 lo, hi; };
    };
    Name() {}
    Name(const NameData &o) : lo(o.lo), hi(o.hi) {}
    Name(const Name &o) : lo(o.lo), hi(o.hi) {}
    Name &operator=(const Name &o) { lo = o.lo; hi = o.hi; return *this; }
};
/* matching device: const members keep this copy in a stack slot of its own. */
struct Key {
    const s128 lo, hi;
    Key(Name o) : lo(o.lo), hi(o.hi) {}
};
struct NameList { const char *name[4]; };
struct Selection { s32 column, row; };
/* The nontrivial copy returns it through a hidden pointer, the first parameter in the definition of func_00165578. */
struct Handle {
    u16 index, serial;
    Handle() {}
    Handle(const Handle &h) : index(h.index), serial(h.serial) {}
};
struct Step;
struct Pad { u8 pad[0x10]; };
struct Table;
struct Hit { Q point, normal; u8 pad20[0xC]; bool hit; };

/* The six words of the first controller's state. */
struct Input {
    u32 held, pressed, unk8, unkC, unk10, unk14;
    bool down(u32 mask) const { return (held & mask) != 0; }
    bool on(u32 mask) const { return (pressed & mask) != 0; }
};

/* The third entry of the shared animation header is its length. */
struct Header { u8 pad0[8]; f32 length; };
struct Item { Header *header; u8 pad4[0xC]; f32 x, y; };
struct Slots {
    Item *item[32];
    s32 mode[32], flags[32];
    s32 unk184[64];
    f32 frame[32], rate[32], end[32];
    f32 offsetX[32], offsetY[32];
    /* matching device: the slot index stays separate from the array offset. */
    void set(s32 slot, s32 value) { mode[slot] = value; }
};
struct Menu {
    s32 unk0;
    Slots slots;
};
struct List { u8 pad[0xC0]; };

struct Sprite {
    s32 id, flags;
    f32 x, y;
    u8 pad10[0x64];
    s32 colors[4];
    void tint(s32 c) { colors[0] = c; colors[1] = c; colors[2] = c; colors[3] = c; }
};

/* Inferred from the allocation and the actor update. */
struct Actor {
    u8 pad[0x40];
    Point position;
    u8 pad50[0x5C];
    bool flagAC;
    u8 padAD[0x53];
    f32 time;
    u8 pad104[0x7C];
};

/* The constructors never throw. */
extern "C" {
void func_00254E68(void *, const char *) throw();
void func_0028AE48(void *);
void func_0038C16C(void *) throw();
void func_0038C18C(void *);
void func_002A2438(void *) throw();
void func_002A2E54(void *);
}

struct Root {
    u8 pad[0x40];
    Root(const char *path) { func_00254E68(this, path); }
};
struct Dialog {
    virtual ~Dialog();
    u8 pad4[0x238];
#ifndef VERSION_SCPS_15096
    u8 pad23C[0x28]; /* four members that are not in the Japanese version, see func_0028AD58 */
#endif
    u8 pad264[0xEC];
    s32 choice;
#ifdef VERSION_SCPS_15096
    u8 pad354[0x2F4]; /* the older dialog has room for fewer characters */
#else
    u8 pad354[0x40C];
#endif
    Dialog(int) {}
};
struct View {
    u8 pad[0x60];
    View() { func_0038C16C(this); }
    ~View() { func_0038C18C(this); }
};
struct Options {
    View *view;
    u8 pad4[0x1EC];
    Options() { func_002A2438(this); }
    ~Options() { func_002A2E54(this); }
};
struct Entry {
    bool wasActive, active;
    virtual ~Entry();
    virtual void update();
    virtual void draw();
};
struct Choice { s32 unk0; const char *key; s32 unk8, unkC, unk10; };

struct Title {
    u8 pad0[0x238];
    Menu menu;
    u8 pad73C[0x760 - 0x238 - sizeof(Menu)];
    s32 music;
    u8 initialized;
    u8 pad765[0xB];
    List continueList, survivalList;
    u8 pad8F0[4];
    Root *root;
    Dialog *dialog;
    Options *options;
    View *view;
    bool loaded;
    u8 pad905[3];
    Entry *entry;
    s32 result, variant, stage;
    s32 net[2];
    Actor *player[2];
    u8 pad928[8];
    Point playerPosition[2];
    f32 playerAngle[2];
    Actor *ape[5];
    u8 pad96C[4];
    Point apePosition[5];
    f32 apeAngle[5];
    s32 ground[24];
    Handle lamp[5];
    f32 fade, fadeSpeed;
    bool fading;
    u8 padA51[0xB];
    f32 scale;
    bool decided;
    u8 padA61[3];
    Sprite *background;
    f32 brightness, timer, limit;
    f32 cameraA74, fieldOfView;
    u8 padA7C[4];
    Q cameraA80;
    List menuList;

    /* matching device: these reference helpers set the order in which element addresses are formed. */
    Actor *&apeAt(s32 i) { return ape[i]; }
    s32 &groundAt(s32 i) { return ground[i]; }
    void Logo(Step *) asm("func_002330FC");
    void Camera(Step *) asm("func_00233E4C");
    void BackGround(Step *) asm("func_00232F5C");
    void ModeSelect(Step *) asm("func_00232094");
    void ContinueSelect(Step *) asm("func_00232664");
    void SurvivalSelect(Step *) asm("func_00232A68");
};
typedef void (Title::*Handler)(Step *);

extern "C" {
extern Input D_006496F8;
extern Pad D_00699D38[];
extern u8 D_00698E48[];
extern void *D_006981A8;
extern s32 D_006354CC;
extern s32 D_00635470;
extern f32 D_00635488;
extern const Vec D_00647CB0[], D_00648070[], D_00648340[], D_00648890[];
extern Choice D_00648520[], D_00648560[], D_006486F0[], D_00648768[];
extern const char *D_006487D8[];
extern const Name D_006487F0[];
extern const char *D_006488E0[][5][16];
extern const NameData D_006E7FD0, D_006E8000, D_006E8050, D_006E8070, D_006E80B0, D_006E80D0, D_006E80F0, D_006E8110;
extern const NameData D_006E8130, D_006E8150, D_006E8170, D_006E8190, D_006E81B0, D_006E81E0, D_006E8200, D_006E8230;
extern const NameData D_006E8250, D_006E8280, D_006E82A0, D_006E82C0;
extern const NameList D_006E8040;
extern const u128 D_006E8090;
extern char D_006E76B0[];
extern char D_006E84D8[];

void func_0015DF6C(void *, const Matrix &);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
/* matching device: names are passed by value here; the matched functions declare the same
   argument as a pointer or a reference to the 32 bytes. This also holds for every other
   function below that takes a Name. */
Handle func_00165578(Key, Words);
void func_00208874(void);
void func_0022EFB0(Title *, f32);
void func_0022EFC4(Title *, f32);
s32 func_0022EFE8(Title *);
f32 func_0022EFF0(Title *);
void func_00236B78(void);
s32 func_0023C194(void *, Name, s32);
/* matching device: the matched definition returns this pointer as an integer. */
Matrix *func_0023CE90(void *);
Selection *func_00256F00(List *);
void func_00256F90(List *, s32, s32, s32);
/* matching device: passes a row and a column that the matched definition does not declare. */
void func_002574D0(List *, s32, s32);
void func_00257800(List *, s32, s32, s32, s32);
void func_002578F0(List *);
void func_002579F8(List *, s32, s32, u128, Words, const char *, const char *, Name);
/* matching device: the colour quadword is declared as four words here. */
void func_00257B88(List *, s32, Words, f32);
s32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
Step *func_0025B758(Title *, const char *);
void func_0025B844(Title *);
void func_0026706C(Root *);
/* matching device: the scene item is kept as an integer handle here; the matched definition uses a pointer. */
s32 func_00267F8C(s32, const Matrix &);
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
void func_002707C8(void);
Table *func_00271668(void);
Table *func_002716BC(void);
void func_00275688(Actor *, s32, Name, Words, Words, Name, Name);
void func_00275DD8(Actor *, Name);
void *func_00276148(Actor *);
void func_00276234(Actor *, Point *);
void func_00276598(Actor *, f32);
s32 func_00276780(Actor *, Name);
void func_002767F4(Actor *);
s32 func_00276B68(Actor *, const Name &, s32, s32, f32);
/* matching device: passes two names that the matched definition does not declare. */
s32 func_00277138(Actor *, Name, Name);
void func_002773BC(Actor *);
f32 func_002773D4(Actor *, s32, s32);
Matrix func_00277E6C(Actor *, const Name &);
void func_00278014(Actor *);
void func_002782D0(Actor *);
void func_002782E0(Actor *);
void func_00278550(Actor *);
/* matching device: the scene item is kept as an integer handle here; the matched definition uses a pointer. */
s32 func_0027F8CC(void *, const Name &, const Matrix &, s32);
void func_002812E0(void *, s32);
/* matching device: passes two quadwords that the matched definition does not declare. */
void func_00281440(void *, u128, Words);
void *func_00281870(void);
void *func_002818B8(void *, Name);
void *func_0028197C(void *, Name);
void *func_00281994(void *);
void func_002819B0(void *, Name);
void func_00285E60(Matrix *, f32, f32);
s32 func_00286EEC(u128, Matrix *, f32 *, f32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
/* matching device: passes a texture name that the matched definition does not declare. */
s32 func_002885D8(s32, const char *);
Sprite *func_002886C0(s32);
void func_002889A8(Sprite *, f32, f32, f32, f32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
void func_0028B560(Dialog *, s32, s32, const char *, const char *, Choice *);
s32 func_0028E3CC(Dialog *);
const char *func_0028E500(Dialog *);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
void func_0028EA44(Menu *);
Item *func_0028EB48(Menu *, s32, s32);
void func_0028EBAC(f32, Menu *, s32, const char *);
void func_0028ED00(Menu *);
void func_0028FFB0(Hit *, u128, u128, s32, f32, s32, s32);
Entry *func_0029BEDC(bool *);
void func_002A36F0(Options *);
void func_002A36FC(Options *, u8);
s32 func_002A3AF4(Options *);
s32 func_002A3B4C(Options *);
s32 func_002A3C4C(Options *);
s32 func_002A3EF4(Options *);
void func_002A4004(Options *);
void func_002A40E0(Options *);
void func_002A41D0(Options *);
void func_002A448C(Options *);
void func_002A4760(Options *);
void func_002A51E4(Options *);
void func_002A5CD0(Options *);
void func_002A73B4(Options *);
Name Octaword_fromText(const char *);
s32 func_0035E404(const char *);
s32 func_0035E474(u32);
s32 func_0035E4AC(u32);
s32 func_0035E4E4(s32, u8);
s32 func_0035E5FC(u32, s32);
s32 func_0035E678(u32, s32);
s32 func_00362178(const Name &);
f32 func_003679A4(void *, f32);
f32 func_0036F4D4(void *);
s32 func_003713F8(Table *, Name);
void func_00371424(Table *, const Name &, s32);
void func_003714F4(Table *, Name, Name);
s32 func_0038AA78(Pad *, s32);
#ifdef VERSION_SCPS_15096
void func_0038C1A0(View *, s32);
#else
void func_0038C1A0(View *, s32, const char *, const char *);
#endif
void func_0038C444(View *, s32);
void func_0038C618(View *, f32, f32);
void func_0038C638(View *);
void func_0038C6B4(View *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
f32 func_004748AC(u128, u128);
/* matching device: typed member pointer in place of the plain pair; the result is not used. */
void func_004F1C30(Title *, const char *, Handler, s32);
void func_0022F058(Title *, Step *);
}

/* A number of screen lines as a part of the height, which the later versions fix at 448. */
#ifdef VERSION_SCPS_15096
extern "C" s32 D_00649DC4; /* screen height */
#define LINE_PLACE(y) ((y) / D_00649DC4)
#else
#define LINE_PLACE(y) ((y) / 448.0f)
#endif

static inline Words pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the two low words of the coordinate pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((Words)zw, (Words)xy);
}
static inline u128 packq(f32 x, f32 y, f32 z, f32 w) { Words p = pack(x, y, z, w); return (u128)p; }
/* matching device: takes the first operand by reference; loading it early changes the order. */
static inline u128 addr(const Point &a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vadd(15, (Vec)a.q, b, r);
    return (u128)r;
}

static inline u128 add(Vec a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return (u128)r;
}

static inline u128 sub(Vec a, Vec b)
{
    Vec r;
    r = __builtin_mips5900_vsub(15, a, b, r);
    return (u128)r;
}

/* The place of one line of the main menu; the later versions move it by a table for the language. */
static inline u128 mainMenuLine(u128 pos, s32 language, s32 line)
{
#ifdef VERSION_SCPS_15096
    return pos;
#else
    return add((Vec)pos, D_00647CB0[language * 4 + line]);
#endif
}

static inline Words withW(Words v, f32 w)
{
    Words tmp;
    /* matching device: insert W using the packed high pair. */
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Words)__builtin_mips5900_pcpyld((Pair)tmp, (Pair)v);
}

static inline u128 withWq(Words v, f32 w)
{
    Words p = withW(v, w);
    return (u128)p;
}

static inline Words axisZ()
{
    Vec v;
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    v = __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
    return (Words)v;
}

/* Both build the matrix in a scratch matrix and copy it out. */
static inline Matrix identity()
{
    Matrix m;
    func_00441F40(&m);
    Pair zero = (Pair)(u128)0;
    Pair w = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair y = __builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    u128 z = (u128)__builtin_mips5900_prot3w((Words)x);
    m.y = (Q)y;
    m.w = (Q)w;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

static inline Matrix translate(Words t)
{
    Matrix m;
    func_00441F40(&m);
    Pair zero = (Pair)(u128)0;
    u128 r0;
    u128 r1;
    u128 r2;
    r0 = (u128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    r0 = (u128)__builtin_mips5900_pcpyud((Pair)r0, zero);
    r1 = (u128)__builtin_mips5900_prot3w((Words)r0);
    r2 = (u128)__builtin_mips5900_prot3w((Words)r1);
    m.y = r0;
    Vec v;
    v = __builtin_mips5900_vmove(7, (Vec)t, v);
    v = __builtin_mips5900_vmove(8, unit, v);
    m.w = (Q)v;
    m.x = r1;
    m.z = r2;
    return Matrix(m);
}

static inline void layTile(Title *self, s32 tile, const Matrix &start)
{
    void *set = func_00281870();
    self->groundAt(tile) = func_0027F8CC(func_0028197C(set, D_006E81B0), D_006487F0[self->stage], start, 0);
}

static inline void sound(const char *key)
{
    Name name = Octaword_fromText(key);
    func_00362178(name);
}

/* The same steps as leave, with the store kept first. */
static inline void quit4(Title *self, Step *step)
{
    self->result = 4;
    /* matching device: an empty statement that keeps the store before the calls. */
    while (0) {}
    func_0025B284(step, 27);
    func_0025B208(step, 25, 0);
}

static inline void startMusic(Title *self)
{
    self->music = func_0035E404("thema30s");
    func_0035E4AC(self->music);
}

static inline void setVolume(Title *self)
{
    func_0035E678(self->music, (s32)(func_003679A4(D_006981A8, 1.0f) * 100.0f));
}

static inline void leave(Title *self, Step *step, s32 result)
{
    self->result = result;
    func_0025B284(step, 27);
    func_0025B208(step, 25, 0);
}

static inline f32 startMotion(Actor *actor, const Name &name)
{
    if (func_00276B68(actor, name, 1, 0, 0.0f))
        func_002767F4(actor);
    return func_002773D4(actor, 0, 0);
}

/* matching device: a macro, because an inline helper materializes the result.
   Count idle time; past the limit, fade the music out and report when it is silent. */
#define FADED(self) \
    ((self)->timer += D_00635488, \
     (self)->timer > (self)->limit \
         && (func_0035E5FC((self)->music, 0), !func_0035E4E4((self)->music, 0)))

/* matching device: the dialog constructor is another file's; its call is written out. */
static inline Dialog *newDialog()
{
    Dialog *dialog = (Dialog *)::operator new(sizeof(Dialog));
    func_0028AE48(dialog);
    return dialog;
}

void func_0022F058(Title *self, Step *step)
{
    Input input = D_006496F8;
    Pad *pad = D_00699D38;

    switch (func_0025B1E0(step)) {
    case 0: {
        Table *table = func_00271668();
        self->initialized = func_003713F8(table, D_006E7FD0);
        func_00288498(1, 16, 0);
        func_00288498(3, 64, 8);
        func_00288498(6, 32, 0);
        func_00288498(32, 8, 8);
        self->scale = 1.0f;
        func_004F1C30(self, "TitleLogo", &Title::Logo, 16);
        func_0028E758(&self->menu, 1, 3, "/etc/title", "ui_title", "ui_title_credit");
        self->menu.slots.mode[1] = 4;
        func_0028E758(&self->menu, 3, 3, "/etc/title", "ui_title", "ui_title_start");
        self->menu.slots.mode[3] = 4;
        self->menu.slots.flags[3] = 8;
        table = func_00271668();
        if ((u8)func_003713F8(table, D_006E8000)) {
            func_0028E758(&self->menu, 2, 1, "/etc/title", "ui_title", "ui_title_pro");
            self->menu.slots.mode[2] = 4;
        }
        NameList names = D_006E8040;
        s32 language = D_006354CC;
        func_00257800(&self->menuList, 1, 4, 0, 0);
        func_0028E758(&self->menu, 4, 3, "/etc/title", "ui_title", "ui_title_menu");
        self->menu.slots.mode[4] = 4;
        for (s32 i = 0; i < 4; i++) {
            if (isDemo()) {
                func_0028E96C(&self->menu, i + 5, 4, names.name[i]);
                self->menu.slots.set(i + 5, 4);
                Item *item = func_0028EB48(&self->menu, i + 5, 0);
                u128 pos = add((Vec)pack(item->x, item->y, 0, 0), (Vec)pack(0.140625f, LINE_PLACE(4.0f), 0, 0));
                if (i == 0) {
                    self->menu.slots.offsetX[5] = 0.0f;
                    self->menu.slots.offsetY[5] = LINE_PLACE(12.0f);
                    pos = add((Vec)pos, (Vec)pack(0, LINE_PLACE(12.0f), 0, 0));
                }
                if (i == 2) {
                    self->menu.slots.offsetX[7] = 0.0f;
                    self->menu.slots.offsetY[7] = LINE_PLACE(-12.0f);
                    pos = add((Vec)pos, (Vec)pack(0, LINE_PLACE(-12.0f), 0, 0));
                }
                pos = mainMenuLine(pos, language, i);
                Words scale = pack(0.8f, 0.8f, 1, 1);
                func_002579F8(&self->menuList, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
            } else {
                func_0028E96C(&self->menu, i + 5, 4, names.name[i]);
                self->menu.slots.set(i + 5, 4);
                Item *item = func_0028EB48(&self->menu, i + 5, 0);
                u128 pos = add((Vec)pack(item->x, item->y, 0, 0), (Vec)pack(0.140625f, LINE_PLACE(4.0f), 0, 0));
                pos = mainMenuLine(pos, language, i);
                Words scale = pack(0.8f, 0.8f, 1, 1);
                func_002579F8(&self->menuList, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
            }
        }
        func_00257B88(&self->menuList, 1, pack(0, 0, 0, 0), 0.5f);

        List *continued = &self->continueList;
        func_00257800(continued, 1, 3, 0, 0);
        func_0028E758(&self->menu, 9, 3, "/etc/title", "ui_title", "ui_title_continue");
        self->menu.slots.mode[9] = 4;
        for (s32 i = 0; i < 3; i++) {
            func_0028E96C(&self->menu, i + 10, 9, names.name[i]);
            self->menu.slots.set(i + 10, 4);
            Item *item = func_0028EB48(&self->menu, i + 10, 0);
            u128 pos = add((Vec)pack(item->x, item->y, 0, 0), (Vec)pack(0.15625f, LINE_PLACE(4.0f), 0, 0));
#ifdef VERSION_SCPS_15096
            if (i == 1)
                pos = sub((Vec)pos, (Vec)pack(0.03125f, 0, 0, 0));
#else
            pos = add((Vec)pos, D_00648070[language * 3 + i]);
#endif
            Words scale = pack(0.8f, 0.8f, 1, 1);
            func_002579F8(continued, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
        }
        func_00257B88(continued, 1, pack(0, 0, 0, 0), 0.5f);
        func_0028E758(&self->menu, 13, 3, "/etc/title", "ui_title", "ui_title_continue_help");
        self->menu.slots.mode[13] = 4;

        List *survival = &self->survivalList;
        func_00257800(survival, 1, 2, 0, 0);
        func_0028E758(&self->menu, 14, 3, "/etc/title", "ui_title", "ui_title_survival");
        self->menu.slots.mode[14] = 4;
        for (s32 i = 0; i < 2; i++) {
            func_0028E96C(&self->menu, i + 16, 14, names.name[i]);
            self->menu.slots.set(i + 16, 4);
            Item *item = func_0028EB48(&self->menu, i + 16, 0);
            u128 pos = add((Vec)pack(item->x, item->y, 0, 0), (Vec)pack(0.13671875f, LINE_PLACE(4.0f), 0, 0));
#ifdef VERSION_SCPS_15096
            if (i == 1)
                pos = add((Vec)pos, (Vec)pack(0.0390625f, 0, 0, 0));
#else
            pos = add((Vec)pos, D_00648340[language * 2 + i]);
#endif
            Words scale = pack(0.8f, 0.8f, 1, 1);
            func_002579F8(survival, 0, i, pos, scale, 0, 0, Octaword_fromText("default"));
        }
        func_00257B88(survival, 1, pack(0, 0, 0, 0), 0.5f);
        func_0028E96C(&self->menu, 15, 14, "wondow");
        self->menu.slots.mode[15] = 3;

        s32 texture = func_002885D8(32, "ui_title_bg");
        Sprite *sprite = func_002886C0(32);
        self->background = sprite;
        sprite->x = 0.0f;
        sprite->y = 0.0f;
        func_00288AB0(sprite, texture, -1, -1);
        func_002889A8(self->background, 0, 0, 1, 1);
        self->brightness = 128.0f;
        self->background->flags &= ~2;
        self->background->tint(0);
        func_00288BD4(self->background, 0, 1);

        if (!D_00635470) {
            if ((D_006496F8.down(0x400)) && (D_006496F8.down(0x800)))
                self->stage = 4;
            else if ((D_006496F8.down(0x2000)) && (D_006496F8.down(0x4000)))
                self->stage = 5;
            else if (D_006496F8.down(0x400))
                self->stage = 0;
            else if (D_006496F8.down(0x800))
                self->stage = 1;
            else if (D_006496F8.down(0x2000))
                self->stage = 2;
            else if (D_006496F8.down(0x4000))
                self->stage = 3;
        }

        if (D_006487D8[self->stage]) {
            func_002819B0(func_00281870(), D_006E8050);
            func_002818B8(func_00281870(), D_006E8070);
            self->root = new Root(D_006487D8[self->stage]);
            func_0026706C(self->root);
            if (self->stage == 1) {
                func_002812E0(func_00281994(func_00281870()), 2);
                Words value = pack(0, 925, 8150, 0);
                func_00281440(func_00281994(func_00281870()), D_006E8090, value);
            }
            self->cameraA74 = 0.0f;
            self->fieldOfView = 75.0f;
            self->cameraA80 = packq(0.14757299f, 0, 0, 0);
            func_004F1C30(self, "Camera", &Title::Camera, 16);

            Actor *actor = new Actor;
            func_00275688(actor, 0, Octaword_fromText("default"), pack(0, 0, 0, 0), pack(0, 0, 0, 0),
                          Octaword_fromText("pl_b_nrm"), Octaword_fromText(D_006E76B0));
            self->player[0] = actor;
            f32 length = startMotion(self->player[0], Octaword_fromText("pl_b_nrm_run_title"));
            self->player[0]->time = length * func_0036F4D4(D_00698E48);
            self->player[0]->flagAC = false;
            {
                const Matrix &start = identity();
                self->net[0] = func_0027F8CC(func_0028197C(func_00281870(), D_006E80B0),
                    Octaword_fromText("gm_b_net"), start, 0);
            }
            self->playerPosition[0].q = packq(-7, 0, 0, 0);
            self->playerAngle[0] = 0.0f;

            actor = new Actor;
            func_00275688(actor, 0, Octaword_fromText("default"), pack(0, 0, 0, 0), pack(0, 0, 0, 0),
                          Octaword_fromText("pl_g_nrm"), Octaword_fromText(D_006E76B0));
            self->player[1] = actor;
            func_00276780(actor, D_006E80D0);
            actor = self->player[1];
            if (func_00276B68(actor, Octaword_fromText("pl_g_nrm_run_title"), 1, 0, 0.0f))
                func_002767F4(actor);
            bool placed = true;
            length = func_002773D4(actor, 0, 0);
            self->player[1]->time = length * func_0036F4D4(D_00698E48);
            self->player[1]->flagAC = false;
            {
                const Matrix &start = identity();
                self->net[1] = func_0027F8CC(func_0028197C(func_00281870(), D_006E80F0),
                    Octaword_fromText("gm_g_clb"), start, 0);
            }
            self->playerPosition[1].q = packq(7, 0, 0, 0);
            self->playerAngle[1] = 0.0f;

            Point spot[5];
            /* Scatter the apes at least 12 units apart; give up after 16 tries for one of them. */
            /* matching device: the original keeps this empty countdown. */
            s32 count = 4;
            do {
                count--;
            } while (count != -1);
            for (s32 i = 0; i < 5; i++) {
                Point p;
                for (s32 tries = 0; tries < 16; tries++) {
                    f32 y = 0.0f;
                    bool apart = true;
                    f32 x = func_0036F4D4(D_00698E48) * 36.0f + -18.0f;
                    f32 z = func_0036F4D4(D_00698E48) * 24.0f + -12.0f;
                    p.q = packq(x, y, z, y);
                    if (i < 2)
                        p[2].set(12.0f);
                    for (s32 j = 0; j < i; j++) {
                        u128 d = sub((Vec)spot[j].q, (Vec)p.q);
                        if (__builtin_sqrtf(func_004748AC(d, d)) < 12.0f) {
                            apart = false;
                            break;
                        }
                    }
                    if (apart)
                        goto found;
                }
                placed = false;
            found:
                if (!placed)
                    break;
                spot[i] = p;
            }

            Words centre;
            if (self->variant == 0)
                centre = pack(0, 0, 35, 0);
            else
                centre = pack(0, 0, -35, 0);
            for (s32 i = 0; i < 5; i++) {
                if (!D_006488E0[self->stage][i][0])
                    break;
                Actor *ape = new Actor;
                Words forward = (Words)axisZ();
                Words foot = pack(0, 0, 0, 1);
                func_00275688(ape, 0, Octaword_fromText("default"), foot, forward,
                              Octaword_fromText(D_006488E0[self->stage][i][0]), Octaword_fromText(D_006E76B0));
                self->apeAt(i) = ape;
                bool second = false;
                for (s32 j = 1; j < 16; j++) {
                    const char *part = D_006488E0[self->stage][i][j];
                    if (!part) {
                        if (second)
                            break;
                        if (self->variant == 1)
                            break;
                        second = true;
                    } else {
                        func_00276780(self->apeAt(i), Octaword_fromText(part));
                    }
                }
                func_00275DD8(self->apeAt(i), D_006E8110);
                func_002773BC(self->apeAt(i));
                self->apeAt(i)->flagAC = false;
                if (placed)
                    self->apePosition[i].q = add((Vec)spot[i].q, (Vec)centre);
                else
                    self->apePosition[i].q = add(D_00648890[i], (Vec)centre);
                self->apeAngle[i] = 0.0f;
                if (self->variant == 0) {
                    length = startMotion(self->apeAt(i), Octaword_fromText("ape_nrm_run_b"));
                    self->ape[i]->time = length * func_0036F4D4(D_00698E48);
                    func_00277138(self->apeAt(i), D_006E8150, D_006E8130);
                } else {
                    if (i < 2) {
                        length = startMotion(self->apeAt(i), Octaword_fromText("ape_nrm_gmrun_b"));
                    } else {
                        length = startMotion(self->apeAt(i), Octaword_fromText("ape_nrm_run_b"));
                    }
                    self->ape[i]->time = length * func_0036F4D4(D_00698E48);
                    func_00277138(self->apeAt(i), D_006E8190, D_006E8170);
                }
            }

            s32 tile = 0;
            for (s32 row = 0; row < 5; row++) {
                for (s32 column = 0; column < 5; column++) {
                    /* The centre tile stays empty. */
                    if (!((column ^ 2) | (row ^ 2)))
                        continue;
                    layTile(self, tile, identity());
                    func_00267F8C(self->groundAt(tile),
                                  translate(pack(column * 512.0f + -1024.0f, 0, row * 512.0f + -1024.0f, 0)));
                    tile++;
                }
            }
        } else {
            func_004F1C30(self, "BackGround", &Title::BackGround, 16);
        }
        self->timer = 0.0f;
        self->limit = 30.0f;
        startMusic(self);
        setVolume(self);
#ifdef VERSION_SCPS_15096
        /* The older version starts to fade in here, the later ones at the end of the next state. */
        func_0026CD6C(0.25f);
#endif
        func_0025B2AC(step);
        break;
    }
    case 1: {
        /* Light one lamp per frame. */
        bool ready = true;
        for (s32 i = 0; i < 5; i++) {
            if (self->variant == 0) {
                if (!func_001651E4(&self->lamp[i]) && self->apeAt(i)) {
                    self->lamp[i] = func_00165578(Name(D_006E81E0), pack(0, 0, 0, 1));
                    ready = false;
                    break;
                }
            } else {
                if (!func_001651E4(&self->lamp[i]) && self->apeAt(i)) {
                    self->lamp[i] = func_00165578(Name(D_006E8200), pack(0, 0, 0, 1));
                    ready = false;
                    break;
                }
            }
        }
        if (ready) {
#ifndef VERSION_SCPS_15096
            func_0026CD6C(0.25f);
#endif
            func_0025B2AC(step);
        }
        break;
    }
    case 2:
        if (func_0038AA78(pad, 0) == 9) {
            sound("COM3_NSYS_OK");
            self->decided = true;
            if (D_006487D8[self->stage])
                func_0025B284(func_0025B758(self, "Camera"), 1);
            func_0025B284(step, 6);
        } else if (self->decided) {
            if (D_006487D8[self->stage])
                func_0025B284(func_0025B758(self, "Camera"), 1);
            func_0025B2AC(step);
        } else if (FADED(self)) {
            quit4(self, step);
        }
        break;
    case 3: {
        f32 zero = 0.0f;
        self->menu.slots.frame[3] = zero;
        self->menu.slots.end[3] = self->menu.slots.item[3]->header->length - 1.0f;
        self->menu.slots.mode[2] = 1;
        self->menu.slots.mode[1] = 1;
        self->menu.slots.mode[3] = 2;
        self->menu.slots.flags[3] = 8;
        self->timer = zero;
        func_0022EFB0(self, 0.5f);
        func_0035E5FC(self->music, 1);
        func_0025B2AC(step);
        /* fall through */
    }
    case 4: {
        Menu *menu = &self->menu;
        func_0022EFF0(self);
        func_0028EBAC(self->fade, menu, 1, 0);
        func_0028EBAC(self->fade, menu, 3, 0);
        func_0028EBAC(self->fade, menu, 2, 0);
        if (!func_0022EFE8(self))
            func_0025B2AC(step);
        break;
    }
    case 5:
        if (FADED(self)) {
            leave(self, step, 4);
        } else if (func_0038AA78(pad, 0) == 9) {
            sound("COM3_NSYS_OK");
            func_0025B2AC(step);
        } else if (!D_00635470 && func_0038AA78(pad + 1, 0) == 6) {
            sound("COM3_NSYS_Cansel");
            quit4(self, step);
        }
        break;
    case 6:
        self->menu.slots.frame[3] = 0.0f;
        self->menu.slots.end[3] = 10.0f;
        self->menu.slots.mode[2] = 1;
        self->menu.slots.mode[1] = 1;
        self->menu.slots.mode[3] = 1;
        self->menu.slots.flags[3] = 4;
        if (D_006487D8[self->stage]) {
            self->brightness = 104.0f;
            self->background->tint(0);
            func_0022EFC4(self, 0.14f);
            func_0025B2AC(step);
        } else {
            self->background->tint(0);
            func_0022EFC4(self, 0.14f);
            func_0025B2AC(step);
        }
        /* fall through */
    case 7:
        func_0022EFF0(self);
        if (self->menu.slots.mode[3] == 0) {
            self->menu.slots.mode[3] = 4;
            func_0025B2AC(step);
        }
        break;
    case 8:
        self->timer = 0.0f;
        func_0035E5FC(self->music, 1);
        func_004F1C30(self, "ModeSelect", &Title::ModeSelect, 16);
        func_0025B2AC(step);
        break;
    case 9: {
        /* matching device: this case loads the controller address again. */
        Pad *pads = D_00699D38;
        Step *select = func_0025B758(self, "ModeSelect");
        if (select) {
            if (func_0025B1E0(select) < 0)
                break;
            if (FADED(self)) {
                self->result = 4;
                func_0025B284(select, -1);
                func_0025B284(step, 27);
                func_0025B208(step, 25, 0);
            } else if (!D_00635470 && func_0038AA78(pads + 1, 0) == 6) {
                sound("COM3_NSYS_Cansel");
                self->result = 4;
                func_0025B284(select, -1);
                func_0025B284(step, 27);
                func_0025B208(step, 25, 0);
            }
#ifdef VERSION_SCPS_15096
            else if (input.down(0x400) && input.down(0x800) && input.down(0x2000) && input.down(0x4000)
                     && input.down(2)) {
                sound("COM2_SYS_StageClear_Peace");
                func_0025B284(select, -1);
                func_0025B284(step, 22);
            }
#else
            else if (!isDemo() && input.down(0x400) && input.down(0x800) && input.down(0x2000) && input.down(0x4000)
                     && input.down(2)) {
                sound("COM2_SYS_StageClear_Peace");
                func_0025B284(select, -1);
                func_0025B284(step, 22);
            }
#endif
        } else {
            Selection chosen = *func_00256F00(&self->menuList);
            if (chosen.row == 0) {
                if (isDemo()) {
                    func_002707C8();
                    Table *table = func_002716BC();
                    func_003714F4(table, D_006E8230, Octaword_fromText(D_006E84D8));
                    func_00208874();
                    leave(self, step, 1);
                } else {
                    func_0025B284(step, 10);
                }
            } else if (chosen.row == 1) {
                if (self->initialized) {
                    func_00256F90(&self->continueList, 0, 0, 0);
                    func_002574D0(&self->continueList, 0, 0);
                } else {
                    func_00256F90(&self->continueList, 0, 0, -3);
                    func_002574D0(&self->continueList, 0, 1);
                }
                func_0025B284(step, 12);
            } else if (chosen.row == 2) {
                func_0025B284(step, 14);
            } else {
                func_002574D0(&self->survivalList, 0, 1);
                func_0025B284(step, 16);
            }
        }
        break;
    }
    case 10:
        self->dialog = newDialog();
        func_0028B560(self->dialog, 0, 1, "/etc/ime", "ui_ime", D_00648520);
        func_0025B2AC(step);
        break;
    case 11:
        if (!func_0028E3CC(self->dialog)) {
            if (self->dialog->choice) {
                func_002707C8();
                func_00236B78();
                Table *table = func_002716BC();
                func_003714F4(table, D_006E8250, Octaword_fromText(func_0028E500(self->dialog)));
                leave(self, step, 1);
            } else {
                func_0025B208(step, 8, 0);
            }
            delete self->dialog;
            self->dialog = 0;
        }
        break;
    case 12:
        func_004F1C30(self, "ContinueSelect", &Title::ContinueSelect, 16);
        func_0025B2AC(step);
        break;
    case 13:
        if (!func_0025B758(self, "ContinueSelect")) {
            if (self->result) {
                Selection chosen = *func_00256F00(&self->continueList);
                if (chosen.row == 0) {
                    leave(self, step, 2);
                } else if (chosen.row == 1) {
                    func_0025B284(step, 20);
                    break;
                } else {
                    func_0025B284(step, 8);
                }
            } else {
                func_0025B284(step, 8);
            }
            func_0035E474(self->music);
            startMusic(self);
            setVolume(self);
        }
        break;
    case 14:
        self->timer = 0.0f;
        self->options = new Options;
        self->view = new View;
#ifdef VERSION_SCPS_15096
        func_0038C1A0(self->view, 1);
#else
        func_0038C1A0(self->view, 1, "/static", "ui_static");
#endif
        func_0038C618(self->view, 1.0f, 0.0f);
        func_0038C444(self->view, 1);
        self->options->view = self->view;
        func_002A36FC(self->options, 0);
        func_0025B2AC(step);
        break;
    case 15: {
        Pad *p = D_00699D38;
        Input *in = &D_006496F8;
        if (isDemo()) {
            self->timer += D_00635488;
            if (func_0038AA78(p, 0) == 5 || func_0038AA78(p, 0) == 6 || in->on(0x400) || in->on(0x2000)
                || func_0038AA78(p, 4) == 1 || func_0038AA78(p, 4) == 2 || func_0038AA78(p, 4) == 3
                || func_0038AA78(p, 4) == 4) {
                self->timer = 0.0f;
                func_0035E5FC(self->music, 1);
            }
            if (self->timer > self->limit * 2.0f * 3.0f) {
                func_0035E5FC(self->music, 0);
                if (!func_0035E4E4(self->music, 0)) {
                    delete self->view;
                    self->view = 0;
                    delete self->options;
                    self->options = 0;
                    quit4(self, step);
                    break;
                }
            }
        }
        func_002A5CD0(self->options);
        func_002A73B4(self->options);
        if (func_0038AA78(p, 0) == 5) {
            if (func_002A3C4C(self->options))
                func_002A36F0(self->options);
        } else if (in->on(1)) {
            func_002A3B4C(self->options);
        } else if (func_0038AA78(p, 0) == 6) {
            if (func_002A3EF4(self->options))
                func_002A36F0(self->options);
        } else if (in->on(0x400) | in->on(0x800)) {
            func_002A4004(self->options);
        } else if (in->on(0x2000) | in->on(0x4000)) {
            func_002A40E0(self->options);
        } else if (func_0038AA78(p, 4) == 1) {
            func_002A41D0(self->options);
        } else if (func_0038AA78(p, 4) == 2) {
            func_002A448C(self->options);
        } else if (func_0038AA78(p, 4) == 3) {
            func_002A4760(self->options);
        } else if (func_0038AA78(p, 4) == 4) {
            func_002A51E4(self->options);
        }
        func_0038C638(self->view);
        func_0038C6B4(self->view);
        setVolume(self);
        if (func_002A3AF4(self->options)) {
            delete self->view;
            self->view = 0;
            delete self->options;
            self->options = 0;
            func_0025B284(step, 8);
        }
        break;
    }
    case 16:
        func_004F1C30(self, "SurvivalSelect", &Title::SurvivalSelect, 16);
        func_0025B2AC(step);
        break;
    case 17:
        if (!func_0025B758(self, "SurvivalSelect")) {
            if (self->result) {
#ifdef VERSION_SCPS_15096
                func_0025B2AC(step);
#else
                if (isDemo())
                    leave(self, step, 3);
                else
                    func_0025B2AC(step);
#endif
            } else {
                func_0025B284(step, 8);
            }
        }
        break;
    case 18:
        self->dialog = newDialog();
        func_0028B560(self->dialog, 0, 1, "/etc/ime", "ui_ime", D_00648768);
        func_0025B2AC(step);
        break;
    case 19:
        if (!func_0028E3CC(self->dialog)) {
            if (self->dialog->choice) {
                func_002707C8();
                func_00236B78();
                Table *table = func_002716BC();
                func_003714F4(table, D_006E8280, Octaword_fromText(func_0028E500(self->dialog)));
                leave(self, step, 3);
            } else {
                func_0025B208(step, 16, 0);
            }
            delete self->dialog;
            self->dialog = 0;
        }
        break;
    case 20:
        self->entry = func_0029BEDC(&self->loaded);
        self->entry->active = true;
        func_0025B2AC(step);
        break;
    case 21:
        self->entry->wasActive = self->entry->active;
        self->entry->update();
        if (self->entry->active)
            self->entry->draw();
        if (!self->entry->active) {
            delete self->entry;
            self->entry = 0;
            if (self->loaded)
                leave(self, step, 2);
            else
                func_0025B284(step, 12);
        }
        break;
    case 22:
        if (!func_0025B758(self, "ModeSelect")) {
            self->dialog = newDialog();
            if (isDemo())
                func_0028B560(self->dialog, 1, 1, "/etc/ime", "ui_ime", D_006486F0);
            else
                func_0028B560(self->dialog, 1, 1, "/etc/ime", "ui_ime", D_00648560);
            func_0025B2AC(step);
        }
        break;
    case 23:
        if (isDemo()) {
            self->timer += D_00635488;
            if (func_0038AA78(pad, 0) == 5 || func_0038AA78(pad, 0) == 6 || input.on(0x400)
                || input.on(0x2000) || input.on(0x800) || input.on(0x4000)
                || input.on(0x1000) || input.on(2) || input.on(1)
                || func_0038AA78(pad, 4) == 1 || func_0038AA78(pad, 4) == 2 || func_0038AA78(pad, 4) == 3
                || func_0038AA78(pad, 4) == 4) {
                self->timer = 0.0f;
                func_0035E5FC(self->music, 1);
            }
            if (self->timer > self->limit * 2.0f * 3.0f) {
                func_0035E5FC(self->music, 0);
                if (!func_0035E4E4(self->music, 0)) {
                    delete self->dialog;
                    self->dialog = 0;
                    quit4(self, step);
                    break;
                }
            }
        }
        if (!func_0028E3CC(self->dialog)) {
            s32 choice = self->dialog->choice;
            if (choice) {
                Name key;
                if (isDemo())
                    key = Octaword_fromText(D_006486F0[choice].key);
                else
                    key = Octaword_fromText(D_00648560[choice].key);
                func_00371424(func_00271668(), key, 1);
            }
            func_0025B208(step, 8, 0);
            delete self->dialog;
            self->dialog = 0;
        }
        break;
    case 24:
        func_0026CD6C(0.25f);
        func_0025B284(step, 26);
        break;
    case 25:
        func_0026CCF0(0.25f);
        func_0025B284(step, 26);
        break;
    case 26:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 27:
        func_002578F0(&self->menuList);
        func_002578F0(&self->continueList);
        func_002578F0(&self->survivalList);
        func_0028EA44(&self->menu);
        func_00288530(32);
        func_00288530(6);
        func_00288530(1);
        func_00288530(33);
        func_0025B844(self);
        break;
    }
    func_0028ED00(&self->menu);

    /* Run everyone forward and wrap the field around the camera. */
    Point p;
    for (s32 i = 0; i < 2; i++) {
        if (self->player[i]) {
            p.q = self->playerPosition[i].q = addr(self->playerPosition[i], (Vec)pack(0, 0, 1.3f, 0));
            for (s32 axis = 0; axis < 3; axis += 2) {
                if (p[axis] < -256.0f)
                    p[axis] = p[axis] + 512.0f;
                else if (p[axis] > 256.0f)
                    p[axis] = p[axis] - 512.0f;
            }
            Hit hit;
            func_0028FFB0(&hit, add((Vec)p.q, (Vec)pack(0, 1000, 0, 0)), add((Vec)p.q, (Vec)pack(0, -1000, 0, 0)),
                          0, 0.0f, 0, 0);
            if (hit.hit) {
                p.q = (u128)hit.point;
                Lane to = self->playerPosition[i][1];
                Lane from = p[1];
                to = func_0044BD5C(from.p->q, from.index);
            }
            func_00276234(self->player[i], &self->playerPosition[i]);
            func_00276598(self->player[i], self->playerAngle[i]);
            Matrix world;
            func_00441F40(&world);
            f32 alpha;
            func_00286EEC(add((Vec)p.q, (Vec)pack(0, 1, 0, 0)), &world, &alpha, 100.0f);
            world.w = withWq((Words)self->playerPosition[i].q, 1.0f);
            func_00285E60(&world, 5.0f, 0.8f);
            func_00278014(self->player[i]);
            func_002782D0(self->player[i]);
            func_002782E0(self->player[i]);
            func_00278550(self->player[i]);
        }
    }
    for (s32 i = 0; i < 5; i++) {
        if (self->apeAt(i)) {
            p.q = self->apePosition[i].q = addr(self->apePosition[i], (Vec)pack(0, 0, 1.3f, 0));
            for (s32 axis = 0; axis < 3; axis += 2) {
                if (p[axis] < -256.0f)
                    p[axis] = p[axis] + 512.0f;
                else if (p[axis] > 256.0f)
                    p[axis] = p[axis] - 512.0f;
            }
            Hit hit;
            func_0028FFB0(&hit, add((Vec)p.q, (Vec)pack(0, 1000, 0, 0)), add((Vec)p.q, (Vec)pack(0, -1000, 0, 0)),
                          0, 0.0f, 0, 0);
            if (hit.hit) {
                p.q = (u128)hit.point;
                Lane to = self->apePosition[i][1];
                Lane from = p[1];
                to = func_0044BD5C(from.p->q, from.index);
            }
            func_00276234(self->apeAt(i), &self->apePosition[i]);
            func_00276598(self->apeAt(i), self->apeAngle[i]);
            Matrix world;
            func_00441F40(&world);
            f32 alpha;
            func_00286EEC(add((Vec)p.q, (Vec)pack(0, 1, 0, 0)), &world, &alpha, 100.0f);
            world.w = withWq((Words)self->apePosition[i].q, 1.0f);
            func_00285E60(&world, 5.0f, 0.8f);
            func_00278014(self->apeAt(i));
            func_002782D0(self->apeAt(i));
            func_002782E0(self->apeAt(i));
            func_00278550(self->apeAt(i));
            const Matrix &hand = func_00277E6C(self->apeAt(i), Name(D_006E82A0));
            func_0015DF6C(func_001652A8(&self->lamp[i]), hand);
        }
    }

    /* Each player carries a net: at the hand joint, or at the ape's hand in the swapped variant. */
    for (s32 i = 0; i < 2; i++) {
        if (self->net[i]) {
            Matrix world;
            func_00441F40(&world);
            if (self->variant == 0) {
                Matrix *joints = func_0023CE90(func_00276148(self->player[i]));
                void *skeleton = func_00276148(self->player[i]);
                s32 hand = func_0023C194(skeleton, Octaword_fromText("loc_handR"), 0);
                Matrix local;
                Matrix base(translate((Words)self->player[i]->position.q));
                func_00441F40(&local);
                func_00441F70(&local, &base, &joints[hand]);
                world.x = local.x;
                world.y = local.y;
                world.z = local.z;
                world.w = local.w;
            } else {
                Matrix joint(func_00277E6C(self->apeAt(i), Name(D_006E82C0)));
                world = joint;
            }
            func_00267F8C(self->net[i], world);
        }
    }

    Point shift;
    p.q = addr(self->playerPosition[0], (Vec)pack(0, 0, 1.3f, 0));
    shift.q = packq(0, 0, 0, 0);
    for (s32 axis = 0; axis < 3; axis += 2) {
        if (p[axis] < -256.0f)
            shift[axis] = 512.0f;
        else if (p[axis] > 256.0f)
            shift[axis] = -512.0f;
    }
    for (s32 i = 0; i < 2; i++)
        if (self->player[i])
            self->playerPosition[i].q = add((Vec)self->playerPosition[i].q, (Vec)shift.q);
    for (s32 i = 0; i < 5; i++)
        if (self->apeAt(i))
            self->apePosition[i].q = add((Vec)self->apePosition[i].q, (Vec)shift.q);
}
