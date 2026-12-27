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
s32 spriteLayers_create(s32, s32, s32);
void Octaword_fromText(Name *, const char *) throw();
void Puppet_construct(Model *, void *, s128, s128, const Name *, const Name *) throw();
void Puppet_setRate(Model *, u32, f32);
void Puppet_show(Model *, s32);
s32 getTexDb(void);
s32 TexDb_findText(s32, const char *);
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *);
void Layout_setFile(Layout *, s32);
void Layout_createSprites(Layout *, s32);
void Layout_clearFlags(Layout *, s32);
void mgsTitleScreen_findCropTracks(Layout *, void *);
void mgsTitleScreen_findLogoTracks(Layout *, void *);
void mgsTitleScreen_findStartTracks(Layout *, void *);
u32 Random_next(void *);
void screen_setClearColor(s32, s32, s32, s32);
void screenFade_fromBlack(f32);
s32 SoundStream_open(const char *);
s32 SoundStream_play(u32);
f32 SoundConfig_scaleMgsMusicStream(s32, f32);
s32 SoundStream_setVolume(u32, s32);
s32 SoundStream_setLoop(u32, s32);

extern const char *D_00693CE0[];
/* matching device: a weak loader pointer is not read ahead of its null check. */
extern Loader *boss_cutinLoader __attribute__((weak));
extern u8 gameRandom[];
extern s32 D_006981A8;
extern const char D_006FD398[], D_006FD3B0[], D_006FD3C0[], D_006FD3D0[], D_006FD3E8[], D_006FD3F8[];
extern const char D_006FD408[], D_006FD418[], D_006FD428[];
}

inline Model::Model(void *owner, s128 position, s128 direction, const Name &key, const Name &motion)
{
    Puppet_construct(this, owner, position, direction, &key, &motion);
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
    if (!boss_cutinLoader)
        boss_cutinLoader = (Loader *)_Znwj(sizeof(Loader));
    return boss_cutinLoader;
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

/* Makes the seven monkeys, loads textures and layouts, chooses the first dance and the colours by chance and starts
 * the music; returns -1 on failure. */
extern "C" s32 mgsTitleScreen_initialize(Title *self)
{
    spriteLayers_create(0x1A, 4, 8);
    Name motion(D_006FD398);

    Model *m = new Model(0, MakeVec4(5.0f, 0, 2.0f, 1.0f), UnitZ(), Name(D_006FD3B0), motion);
    self->left = m;
    Puppet_setRate(m, 0, 0.2f);
    m->flagAC = false;
    m->flag121 = false;

    m = new Model(0, MakeVec4(-5.0f, 0, -2.0f, 1.0f), UnitZ(), Name(D_006FD3C0), motion);
    self->right = m;
    Puppet_setRate(m, 0, 0.2f);
    m->flagAC = false;
    m->flag121 = false;

    for (s32 i = 0; i < 5; i++) {
        m = new Model(0, MakeVec4(-5.0f, 0, -2.0f, 1.0f), UnitZ(), Name(D_006FD3C0), motion);
        self->crowd[i] = m;
        Puppet_setRate(m, 0, 0.2f);
        m->flagAC = false;
        m->flag121 = false;
        Puppet_show(m, 0);
    }

    s32 manager = getTexDb();
    for (s32 i = 0; i < 3; i++)
        self->textures[i] = TexDb_findText(manager, D_00693CE0[i]);

    Layout *layout = NewLayout();
    self->crop = layout;
    if (!layout)
        return -1;
    s32 id = LayoutFinder_find(GetLoader(), D_006FD3E8, D_006FD3D0, D_006FD3F8);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1A);
    Layout_clearFlags(layout, 4);
    mgsTitleScreen_findCropTracks(layout, self->cropTracks);

    layout = NewLayout();
    self->logo = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(), D_006FD408, D_006FD3D0, D_006FD3F8);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1A);
    Layout_clearFlags(layout, 4);
    mgsTitleScreen_findLogoTracks(layout, self->logoTracks);

    layout = NewLayout();
    self->start = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(), D_006FD418, D_006FD3D0, D_006FD3F8);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1A);
    Layout_clearFlags(layout, 4);
    mgsTitleScreen_findStartTracks(layout, self->startTracks);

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
    self->pattern = (Random_next(gameRandom) >> 6) & 3;
    self->line = (Random_next(gameRandom) >> 8) % 11;
    screen_setClearColor(0xFF, 0xFF, 0xFF, 0x80);
    screenFade_fromBlack(1.0f);
    self->stream = SoundStream_open(D_006FD428);
    if (self->stream != -1) {
        SoundStream_play(self->stream);
        SoundStream_setVolume(self->stream, (s32)(SoundConfig_scaleMgsMusicStream(D_006981A8, 1.0f) * 100.0f));
    }
    SoundStream_setLoop(self->stream, 1);
    return 0;
}
