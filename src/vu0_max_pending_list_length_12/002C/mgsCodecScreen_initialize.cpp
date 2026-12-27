/* matching device: -mvu0-use-vf1-vf31 for the up vector, and a pending list of 12 memory references for the order of
   the first stores. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack pairs of floating lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

static inline u128 UnitZ()
{
    v4sf v;
    v = __builtin_mips5900_vsub(11, vz, vz, v);
    v = __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
    return (u128)v;
}

struct Name {
    u128 a, b;
};

/* Partial layouts inferred from the allocations and field accesses. */
struct Layout {
    f32 *header;
    s32 f4, f8, fC, f10, f14, f18;
};
struct Loader {
    u8 pad;
};
/* The path and key of the archive for each screen variant. */
struct Archives {
    const char *entries[3][2];
};
struct Titles {
    const char *names[3];
};
struct Actor;
struct Task;
struct Screen {
    u8 pad0[0x64];
    u8 callTracks[0x20];
    u8 tracks84[0xF0];
    u8 tracks174[0x20];
    u8 tracks194[0x10];
    u8 tracks1A4[0x60];
    u8 choiceTracks[3][0x20];
    Layout *call;
    Layout *layout268, *layout26C, *layout270, *layout274, *layout278, *layout27C;
    Layout *choices[3];
    s32 m28C;
    void *scene, *effects;
    Actor *actor;
    s16 state, variant;
    s32 m2A0, flags, m2A8, m2AC;
    u8 pad2B0[0x14];
    Task *task;
};

extern "C" {
/* matching device: a weak loader pointer is not read ahead of its null check. */
extern Loader *boss_cutinLoader __attribute__((weak));
extern void *MGSCodecDocfaceTagHandler_vtable[];
extern const Name D_006FC200, D_006FC220, D_006FC240, D_006FC260, D_006FC280, D_006FC2A0, D_006FC2C0, D_006FC2E0,
    D_006FC300, D_006FC320, D_006FC340, D_006FC360, D_006FC380;
extern const Archives D_006FC410;
extern const Titles D_006FC470;
extern const char D_006FC480[], D_006FC490[], D_006FC4A0[], D_006FC4B0[], D_006FC4C0[], D_006FC4D0[], D_006FC4E0[],
    D_006FC4F0[], D_006FC500[], D_006FC518[];
void Octaword_fromText(Name *, const char *);
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *);
void Layout_setFile(Layout *, s32);
void Layout_createSprites(Layout *, s32);
void Layout_clearFlags(Layout *, s32);
void Layout_setOffset(Layout *, f32, f32);
void mgsCodecScreen_findCallTracks(Layout *, void *);
void mgsCodecScreen_findFrequencyTracks(Layout *, void *);
void mgsCodecScreen_findFaceTracks(Layout *, void *, s32);
void mgsCodecScreen_findTalkCropTrack(Layout *, void *);
void mgsCodecScreen_findPeakTracks(Layout *, void *);
void mgsCodecScreen_findMainTracks(Layout *, void *);
void *getSceneManager();
void *SceneManager_create(void *, const Name *);
void *SceneManager_find(void *, const Name *);
void Scene_addDefaultLights(void *);
void Puppet_constructInScene(Actor *, s32, const Name *, u128, u128, const Name *, const Name *);
s32 Puppet_attachModel(Actor *, const Name *);
s32 Puppet_replaceTexture(Actor *, const Name *, const Name *);
void Puppet_createSimulations(Actor *);
void Puppet_show(Actor *, s32);
void TagHandler_construct_base(Task *);
void TagHandler_setTag(Task *, const char *);
void tags_addHandler(Task *);
}

struct Actor {
    u8 pad0[0xA1];
    u8 mA1;
    u8 padA2[0xAC - 0xA2];
    u8 mAC;
    u8 padAD[0xF0 - 0xAD];
    u8 mF0;
    u8 padF1[0x176 - 0xF1];
    u8 m176;
    u8 pad177[9];
};
struct Task {
    void **vtable;
    u8 pad4[0x2C];
    u8 active;
    u8 pad31[0xF];
};

static inline Task *CreateTask()
{
    Task *task = new Task;
    TagHandler_construct_base(task);
    task->vtable = MGSCodecDocfaceTagHandler_vtable;
    return task;
}

static inline Layout *CreateLayout()
{
    Layout *layout = new Layout;
    layout->header = 0;
    layout->f8 = 0;
    layout->f4 = 0;
    layout->fC = 0;
    layout->f10 = 0;
    layout->f14 = 0;
    return layout;
}

static inline Loader *GetLoader(Loader **slot)
{
    if (!*slot)
        *slot = new Loader;
    return *slot;
}

/* Loads everything for radio calls; the variant 0, 1 or 2 selects the pictures of the title, the call scene or the
 * pause menu. */
extern "C" s32 mgsCodecScreen_initialize(Screen *self, s32 variant)
{
    Name key, target, name;
    Loader **loader = &boss_cutinLoader;

    self->flags = 1;
    self->state = -1;
    self->m2A8 = 0;
    self->call = 0;
    self->variant = variant;
    self->m2A0 = 0;
    self->m2AC = 0;
    self->actor = 0;
    self->task = 0;

    key = D_006FC200;
    void *scene = SceneManager_create(getSceneManager(), &key);
    self->scene = scene;
    key = D_006FC220;
    self->effects = SceneManager_find(getSceneManager(), &key);
    Scene_addDefaultLights(scene);

    Actor *actor = new Actor;
    key = D_006FC240;
    u128 rotation = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    u128 up = UnitZ();
    Octaword_fromText(&name, D_006FC480);
    Octaword_fromText(&target, D_006FC490);
    Puppet_constructInScene(actor, 0, &key, rotation, up, &name, &target);
    self->actor = actor;
    name = D_006FC260;
    Puppet_attachModel(actor, &name);
    name = D_006FC280;
    Puppet_attachModel(actor, &name);
    name = D_006FC2A0;
    Puppet_attachModel(actor, &name);
    name = D_006FC2C0;
    Puppet_attachModel(actor, &name);
    name = D_006FC2E0;
    target = D_006FC300;
    Puppet_replaceTexture(actor, &target, &name);
    name = D_006FC320;
    target = D_006FC340;
    Puppet_replaceTexture(actor, &target, &name);
    name = D_006FC360;
    target = D_006FC380;
    Puppet_replaceTexture(actor, &target, &name);
    Puppet_createSimulations(actor);
    actor->mAC = 0;
    Puppet_show(actor, 0);
    actor->m176 = 0;

    Archives archives = D_006FC410;
    actor->mF0 = 0;
    actor->mA1 = 0;

    s32 id = LayoutFinder_find(GetLoader(loader), D_006FC4A0, archives.entries[variant][0], archives.entries[variant][1]);
    Layout *layout;
    if (id) {
        layout = CreateLayout();
        self->call = layout;
        Layout_setFile(layout, id);
        Layout_createSprites(layout, 0x1B);
        Layout_clearFlags(layout, 4);
        mgsCodecScreen_findCallTracks(layout, self->callTracks);
        self->flags |= 0x8000;
    }

    layout = CreateLayout();
    self->layout268 = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(loader), D_006FC4B0, archives.entries[variant][0], archives.entries[variant][1]);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x21);
    Layout_clearFlags(layout, 4);

    layout = CreateLayout();
    self->layout26C = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(loader), D_006FC4C0, archives.entries[variant][0], archives.entries[variant][1]);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x21);
    Layout_clearFlags(layout, 4);

    layout = CreateLayout();
    self->layout270 = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(loader), D_006FC4D0, archives.entries[variant][0], archives.entries[variant][1]);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1B);
    Layout_clearFlags(layout, 4);
    mgsCodecScreen_findMainTracks(layout, self->tracks84);

    layout = CreateLayout();
    self->layout27C = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(loader), D_006FC4E0, archives.entries[variant][0], archives.entries[variant][1]);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1B);
    Layout_clearFlags(layout, 4);
    mgsCodecScreen_findPeakTracks(layout, self->tracks1A4);

    layout = CreateLayout();
    self->layout274 = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(loader), D_006FC4F0, archives.entries[variant][0], archives.entries[variant][1]);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1B);
    Layout_clearFlags(layout, 4);
    mgsCodecScreen_findFrequencyTracks(layout, self->tracks174);

    layout = CreateLayout();
    self->layout278 = layout;
    if (!layout)
        return -1;
    id = LayoutFinder_find(GetLoader(loader), D_006FC500, archives.entries[variant][0], archives.entries[variant][1]);
    if (!id)
        return -1;
    Layout_setFile(layout, id);
    Layout_createSprites(layout, 0x1B);
    Layout_clearFlags(layout, 4);
    mgsCodecScreen_findTalkCropTrack(layout, self->tracks194);

    for (s32 i = 0; i < 3; i++) {
        Titles titles = D_006FC470;
        /* matching device: form the address with the offset first. */
        Layout **slot = (Layout **)((u32)i * 4 + (u32)self + 0x280);
        layout = CreateLayout();
        *slot = layout;
        if (!layout)
            return -1;
        id = LayoutFinder_find(GetLoader(&boss_cutinLoader), titles.names[i], archives.entries[variant][0], archives.entries[variant][1]);
        if (!id)
            return -1;
        Layout_setFile(layout, id);
        Layout_createSprites(layout, 0x1B);
        Layout_clearFlags(layout, 4);
        mgsCodecScreen_findFaceTracks(layout, self->choiceTracks[i], i == 2 ? 5 : 3);
    }
    Layout_setOffset(self->choices[0], 0.5f, 0.0f);

    Task *task = CreateTask();
    TagHandler_setTag(task, D_006FC518);
    self->task = task;
    task->active = 0;
    tags_addHandler(task);
    return 0;
}
