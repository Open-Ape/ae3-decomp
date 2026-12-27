#include "common.h"

/* Panel types inferred from the allocation sizes, name lookups and frame reads. */
struct Name { s128 lo, hi; };
struct Header { u8 pad[8]; f32 frames; };
struct Group {
    Header *header;
    s32 fields[6];
    Group() {
        header = 0;
        fields[1] = 0;
        fields[0] = 0;
        fields[2] = 0;
        fields[3] = 0;
        fields[4] = 0;
    }
};
struct PairPanel { Group *group; s32 first, second, index; bool done; };
struct Track { Group *group; bool active; f32 speed, frame, last; bool done; s32 id; };
struct ListPanel { Group *group; s32 index, ids[4]; bool done; };
struct Loader {};

extern "C" {
extern Loader *boss_cutinLoader;
extern Name D_006DE4D0;
extern char D_006DE4F0[], D_006DE500[], D_006DE510[], D_006DE520[], D_006DE530[];
extern char D_006DE538[], D_006DE540[], D_006DE550[], D_006DE560[], D_006DE570[];
extern char D_006DE580[], D_006DE590[], D_006DE5A0[], D_006DE5B0[], D_006DE5C0[];
extern char D_006DE5D0[], D_006DE5E0[], D_006DE5E8[];
extern char D_006477F0[];
extern PairPanel *D_00647800;
extern Track *D_00647804, *D_00647808;
extern ListPanel *D_0064780C;
extern void *D_006477F8, *D_006477FC;
extern bool D_0073B244;
extern s32 D_0073B248;

Name Octaword_fromText(const char *);
void stageSounds_loadForArea(Name *);
void MemoryManager_pushGroup(const char *);
void *getSceneManager();
s32 SceneManager_create(void *, Name *);
void stageFiles_loadDirectory(const char *);
void collisionWorld_create(s32);
void *stageFiles_getDirectory();
void scene_loadFiles(void *);
void shadow_start(s32);
void spriteLayers_create(s32, s32, s32);
void StepRunner_start(void *, void (*)());
void characterSelect_begin();
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *);
Loader *getLayoutFinder();
void Layout_setFile(Group *, s32);
void Layout_createSprites(Group *, s32);
void Layout_clearFlags(Group *, s32);
void Layout_visitPictures(Group *);
s32 Layout_findPictureOrFirst(Group *, const char *);
void CharacterSelectCamera_construct(void *);
void CharacterSelectModels_construct(void *);
s32 bgm_load(const char *, s32);
void bgm_play(s32);
void stageFiles_preloadDirectory(const char *);
}

static inline void loadGroup(Group *&slot, const char *name, bool first = false)
{
    Group *g = new Group;
    slot = g;
    Loader *loader;
    if (first) {
        if (!boss_cutinLoader)
            boss_cutinLoader = new Loader;
        loader = boss_cutinLoader;
    } else {
        loader = getLayoutFinder();
    }
    Layout_setFile(g, LayoutFinder_find(loader, name, D_006DE510, D_006DE530));
    Layout_createSprites(g, 18);
    Layout_clearFlags(slot, 12);
    Layout_visitPictures(slot);
}

static inline Track *createTrack(const char *name, const char *part, bool clearBeforeLookup)
{
    Track *track = new Track;
    loadGroup(track->group, name);
    /* matching device: reuse the lookup argument for the frame read. */
    register Group *group asm("a0") = track->group;
    track->active = true;
    track->speed = 0.5f;
    track->frame = 0;
    track->last = group->header->frames - 1.0f;
    if (clearBeforeLookup)
        track->done = false;
    track->id = Layout_findPictureOrFirst(group, part);
    return track;
}

/* Loads the files, pictures, models, camera and music for the choice between boy and girl and sets the first step. */
extern "C" void CharacterSelectScene_begin()
{
    Name name = Octaword_fromText(D_006DE4F0);
    stageSounds_loadForArea(&name);
    MemoryManager_pushGroup(D_006DE500);
    name.hi = D_006DE4D0.hi;
    name.lo = D_006DE4D0.lo;
    SceneManager_create(getSceneManager(), &name);
    stageFiles_loadDirectory(D_006DE510);
    collisionWorld_create(0);
    scene_loadFiles(stageFiles_getDirectory());
    shadow_start(1);
    spriteLayers_create(33, 64, 64);
    spriteLayers_create(18, 64, 64);
    StepRunner_start(D_006477F0, characterSelect_begin);

    PairPanel *pair = new PairPanel;
    loadGroup(pair->group, D_006DE520, true);
    pair->index = 0;
    pair->first = Layout_findPictureOrFirst(pair->group, D_006DE538);
    pair->second = Layout_findPictureOrFirst(pair->group, D_006DE540);
    pair->done = false;
    D_00647800 = pair;

    D_00647804 = createTrack(D_006DE550, D_006DE560, true);
    Track *other = createTrack(D_006DE570, D_006DE580, false);
    other->done = false;
    D_00647808 = other;

    ListPanel *list = new ListPanel;
    loadGroup(list->group, D_006DE590);
    list->index = 0;
    list->ids[0] = Layout_findPictureOrFirst(list->group, D_006DE5A0);
    list->ids[1] = Layout_findPictureOrFirst(list->group, D_006DE5B0);
    list->ids[2] = Layout_findPictureOrFirst(list->group, D_006DE5C0);
    list->ids[3] = Layout_findPictureOrFirst(list->group, D_006DE5D0);
    list->done = false;
    D_0064780C = list;

    void *p = ::operator new(0x30);
    CharacterSelectCamera_construct(p);
    D_006477F8 = p;
    p = ::operator new(0x50);
    CharacterSelectModels_construct(p);
    D_006477FC = p;
    D_0073B244 = false;
    D_0073B248 = bgm_load(D_006DE5E0, 1);
    bgm_play(D_0073B248);
    stageFiles_preloadDirectory(D_006DE5E8);
}
