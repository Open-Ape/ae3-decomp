#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *text);
};

struct Model {
    u8 pad0[0xAC];
    bool flagAC;
    u8 padAD[0x74];
    bool flag121;
    u8 pad122[0x5E];
    Model(void *owner, s128 position, s128 direction, const Name &key, const Name &motion);
};

struct Layout {
    f32 *header;
    s32 f4, f8, fC, f10, f14, f18;

    void init()
    {
        header = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};

struct Loader {
    u8 pad;
};

/* Title screen of the minigame selection; names and layout are inferred from the calls and field accesses. */
struct Title {
    u8 pad0[0x20];
    u8 cropTracks[0x20];
    u8 logoTracks[0x20];
    u8 startTracks[0x20];
    s128 v80, v90, vA0, vB0, vC0, vD0;
    s32 textures[3];
    s32 owner;
    Model *left, *right;
    Model *crowd[5];
    Layout *crop, *logo, *start;
    s16 state, next;
    s32 m11C, m120, m124;
    s32 stream;
    s32 pattern, line;
    f32 m134, m138, m13C, m140, m144, m148;
};

extern "C" {
void *_Znwj(u32);
s32 func_00288498(s32, s32, s32);
void Octaword_fromText(Name *, const char *) throw();
void func_00275460(Model *, void *, s128, s128, const Name *, const Name *) throw();
void func_00277118(Model *, u32, f32);
void func_0027651C(Model *, s32);
s32 func_0028A31C(void);
s32 func_0028A508(s32, const char *);
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Layout *, s32);
void func_0038D610(Layout *, s32);
void func_0038DA5C(Layout *, s32);
void func_002D6670(Layout *, void *);
void func_002D66CC(Layout *, void *);
void func_002D6728(Layout *, void *);
u32 func_0036F444(void *);
void func_00283D30(s32, s32, s32, s32);
void func_0026CD6C(f32);
s32 func_0035E404(const char *);
s32 func_0035E4AC(u32);
f32 func_00367E20(s32, f32);
s32 func_0035E678(u32, s32);
s32 func_0035E5FC(u32, s32);

extern const char *D_00693CE0[];
/* matching device: a weak loader pointer is not read ahead of its null check. */
extern Loader *D_006A3320 __attribute__((weak));
extern u8 D_00698E48[];
extern s32 D_006981A8;
extern const char D_006FD398[], D_006FD3B0[], D_006FD3C0[], D_006FD3D0[], D_006FD3E8[], D_006FD3F8[];
extern const char D_006FD408[], D_006FD418[], D_006FD428[];
}

inline Model::Model(void *owner, s128 position, s128 direction, const Name &key, const Name &motion)
{
    func_00275460(this, owner, position, direction, &key, &motion);
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    v4si zw;
    /* matching device: lane packs */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return (s128)__builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

/* Allocated without a constructor call: that would add a cleanup branch and change the shared addresses below. */
static inline Layout *NewLayout()
{
    Layout *layout = (Layout *)_Znwj(sizeof(Layout));
    layout->init();
    return layout;
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = (Loader *)_Znwj(sizeof(Loader));
    return D_006A3320;
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

extern "C" s32 func_002D6784(Title *self)
{
    func_00288498(0x1A, 4, 8);
    Name motion(D_006FD398);

    Model *m = new Model(0, MakeVec4(5.0f, 0, 2.0f, 1.0f), UnitZ(), Name(D_006FD3B0), motion);
    self->left = m;
    func_00277118(m, 0, 0.2f);
    m->flagAC = false;
    m->flag121 = false;

    m = new Model(0, MakeVec4(-5.0f, 0, -2.0f, 1.0f), UnitZ(), Name(D_006FD3C0), motion);
    self->right = m;
    func_00277118(m, 0, 0.2f);
    m->flagAC = false;
    m->flag121 = false;

    for (s32 i = 0; i < 5; i++) {
        m = new Model(0, MakeVec4(-5.0f, 0, -2.0f, 1.0f), UnitZ(), Name(D_006FD3C0), motion);
        self->crowd[i] = m;
        func_00277118(m, 0, 0.2f);
        m->flagAC = false;
        m->flag121 = false;
        func_0027651C(m, 0);
    }

    s32 manager = func_0028A31C();
    for (s32 i = 0; i < 3; i++)
        self->textures[i] = func_0028A508(manager, D_00693CE0[i]);

    Layout *layout = NewLayout();
    self->crop = layout;
    if (!layout)
        return -1;
    s32 id = func_0038FCC4(GetLoader(), D_006FD3E8, D_006FD3D0, D_006FD3F8);
    if (!id)
        return -1;
    func_0038D2DC(layout, id);
    func_0038D610(layout, 0x1A);
    func_0038DA5C(layout, 4);
    func_002D6670(layout, self->cropTracks);

    layout = NewLayout();
    self->logo = layout;
    if (!layout)
        return -1;
    id = func_0038FCC4(GetLoader(), D_006FD408, D_006FD3D0, D_006FD3F8);
    if (!id)
        return -1;
    func_0038D2DC(layout, id);
    func_0038D610(layout, 0x1A);
    func_0038DA5C(layout, 4);
    func_002D66CC(layout, self->logoTracks);

    layout = NewLayout();
    self->start = layout;
    if (!layout)
        return -1;
    id = func_0038FCC4(GetLoader(), D_006FD418, D_006FD3D0, D_006FD3F8);
    if (!id)
        return -1;
    func_0038D2DC(layout, id);
    func_0038D610(layout, 0x1A);
    func_0038DA5C(layout, 4);
    func_002D6728(layout, self->startTracks);

    self->v80 = UnitZ();
    self->v90 = UnitZ();
    self->vA0 = MakeVec4(5.0f, 0, 2.0f, 1.0f);
    self->state = 0;
    self->next = 0;
    self->m120 = 0;
    self->m11C = 0;
    self->m124 = 1;
    self->vA0 = MakeVec4(-5.0f, 0, -2.0f, 1.0f); /* retail writes this field twice */
    self->vC0 = (s128)vz;
    self->vD0 = UnitZ();
    self->m134 = 0;
    self->m138 = 0;
    self->m13C = 0;
    self->m140 = 0;
    self->m144 = 1.0f;
    self->m148 = 0;
    self->pattern = (func_0036F444(D_00698E48) >> 6) & 3;
    self->line = (func_0036F444(D_00698E48) >> 8) % 11;
    func_00283D30(0xFF, 0xFF, 0xFF, 0x80);
    func_0026CD6C(1.0f);
    self->stream = func_0035E404(D_006FD428);
    if (self->stream != -1) {
        func_0035E4AC(self->stream);
        func_0035E678(self->stream, (s32)(func_00367E20(D_006981A8, 1.0f) * 100.0f));
    }
    func_0035E5FC(self->stream, 1);
    return 0;
}
