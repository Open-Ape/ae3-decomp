#include "common.h"
#include "name_compare.h"

/* Layouts inferred from the group loads, picture setup and stage search. */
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
struct Loader {};
struct Panel { Group *group; f32 width, frame, offset[3]; };
struct Marker { Group *group; f32 value; };
struct List { u8 pad[0x198]; s32 selected; };
struct Guide { Group *group; s32 pad; f32 last, frame; s32 ids[4]; };
struct Sprite { u8 pad[0x14]; s32 width, height; };
struct Picture { u8 data[0x18]; };
struct Table {
    Picture pictures[2];
    bool done[2];
    void *entries[8];
    char text[32];
    s32 next, timer, index, state;
    f32 alpha;
};
struct Menu {
    u8 pad[8];
    void *scene;
    u8 padC[0x34];
    bool active;
    s32 key, current, pending, previous, status;
};
struct Name { s128 lo, hi; };
struct Stage { char name[32], label[32]; };

extern "C" {
extern Loader *boss_cutinLoader;
extern char warpGate_step[];
extern Panel *warpGate_clearMark;
extern List *warpGate_stageRow;
extern void *warpGate_monkeyCount, *warpGate_bestTime, *warpGate_modeHelp;
extern Marker *warpGate_stageTitle;
extern Guide *warpGate_arrows;
extern Table *warpGate_preview;
extern bool warpGate_isFinished, warpGate_isApproaching;
extern s32 warpGate_stage, warpGate_newestStage, warpGate_isEntering;
extern Stage warpGate_stages[];
extern Name D_006F85C0, D_006F85E0, D_006F8600;
extern char D_006F8620[], D_006F8640[], D_006F8650[], D_006F8660[], D_006F8670[];
extern char D_006F8680[], D_006F8690[], D_006F86A0[], D_006F86A8[], D_006F86B0[], D_006F86B8[];

void stageFiles_endPreload();
void **fileReader();
s32 FileReader_getDefaultAllocator(void **);
s32 FileReader_openChunkFile(void **, const char *, s32, s32, s32, s32);
void FileReader_updateChunkFiles(void **, s32);
Sprite *FileReader_getChunkFileHead(void **, s32);
void FileReader_setChunkSize(void **, s32, s32, s32, s32);
void StagePreview_construct(Table *);
void _ZN8Ipicture10initializeEii(Picture *, s32, s32);
void spriteLayers_create(s32, s32, s32);
void MemoryManager_pushGroup(const char *);
void PackDirectory_construct(void *, const char *);
void StageRow_construct(List *);
void MonkeyCount_construct(void *);
void BestTime_construct(void *);
void StageModeHelp_construct(void *);
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *);
Loader *getLayoutFinder();
void Layout_setFile(Group *, s32);
void Layout_createSprites(Group *, s32);
void Layout_clearFlags(Group *, s32);
void Layout_setTextureMode(Group *, s32);
void Layout_visitPictures(Group *);
s32 Layout_findPictureOrFirst(Group *, const char *);
void *getGameValues();
void Variables_getText(Name *, void *, const Name *);
s32 strcmp(const char *, const char *) throw();
s32 gameProgress_hasCaughtAllMonkeys();
void StepRunner_start(void *, void (*)());
void warpGate_approach();
}

/* matching device: specialize the loader to keep each resource name local to its call. */
template <char *name, bool inlineLoader>
static inline void loadGroup(Group *&slot)
{
    Group *g = new Group;
    slot = g;
    Loader *loader;
    if (inlineLoader) {
        if (!boss_cutinLoader)
            boss_cutinLoader = new Loader;
        loader = boss_cutinLoader;
    } else {
        loader = getLayoutFinder();
    }
    const char *archive = D_006F8660;
    s32 id = LayoutFinder_find(loader, name, D_006F8650, archive);
    Layout_setFile(g, id);
    Layout_createSprites(g, 15);
    Layout_clearFlags(slot, 12);
    Layout_setTextureMode(slot, 5);
    Layout_visitPictures(slot);
}

static inline bool emptyLongName(const Name &n)
{
    return emptyName(n.lo) && emptyName(n.hi);
}

/* Loads the pictures of the travel station, creates its displays, finds the newest and the preselected stage in the
 * game values and starts the first step. */
extern "C" void WarpGateScreen_open(Menu *self)
{
    stageFiles_endPreload();
    if (!warpGate_preview) {
        void **manager = fileReader();
        self->key = FileReader_openChunkFile(manager, D_006F8620, FileReader_getDefaultAllocator(fileReader()), 64, -1, -1);
        FileReader_updateChunkFiles(manager, 1);
        Sprite *info = FileReader_getChunkFileHead(manager, self->key);
        FileReader_setChunkSize(manager, self->key, info->width, 2, info->height);
        self->previous = self->pending = self->current = -1;
        self->status = 0;
        Table *t = new Table;
        StagePreview_construct(t);
        warpGate_preview = t;
        _ZN8Ipicture10initializeEii(&t->pictures[0], 256, 256);
        _ZN8Ipicture10initializeEii(&t->pictures[1], 256, 256);
        t->done[1] = t->done[0] = false;
        t->next = 0;
        t->timer = 0;
        t->index = 0;
    }
    spriteLayers_create(15, 128, 0);
    MemoryManager_pushGroup(D_006F8640);
    void *scene = ::operator new(0x40);
    PackDirectory_construct(scene, D_006F8650);
    self->scene = scene;
    List *list = new List;
    StageRow_construct(list);
    warpGate_stageRow = list;

    Panel *panel = new Panel;
    loadGroup<D_006F8670, true>(panel->group);
    panel->width = panel->group->header->frames - 1.0f;
    panel->frame = 0;
    panel->offset[0] = 0.3f;
    panel->offset[1] = 0.34f;
    panel->offset[2] = 0.38f;
    warpGate_clearMark = panel;
    void *p = ::operator new(0x4C);
    MonkeyCount_construct(p);
    warpGate_monkeyCount = p;

    Marker *marker = new Marker;
    loadGroup<D_006F8680, true>(marker->group);
    marker->value = 1.0f;
    warpGate_stageTitle = marker;
    p = ::operator new(0x60);
    BestTime_construct(p);
    warpGate_bestTime = p;
    p = ::operator new(0x30);
    StageModeHelp_construct(p);
    warpGate_modeHelp = p;

    Guide *guide = new Guide;
    loadGroup<D_006F8690, false>(guide->group);
    guide->last = guide->group->header->frames - 1.0f;
    guide->frame = 0;
    guide->ids[0] = Layout_findPictureOrFirst(guide->group, D_006F86A0);
    guide->ids[1] = Layout_findPictureOrFirst(guide->group, D_006F86A8);
    guide->ids[2] = Layout_findPictureOrFirst(guide->group, D_006F86B0);
    guide->ids[3] = Layout_findPictureOrFirst(guide->group, D_006F86B8);
    warpGate_arrows = guide;
    warpGate_isApproaching = true;
    warpGate_isEntering = 0;
    warpGate_stage = 0;

    Name label, result, key;
    void *table = getGameValues();
    Name *keyPtr = &key;
    *keyPtr = D_006F85C0;
    Variables_getText(&result, table, keyPtr);
    label = result;
    warpGate_newestStage = -1;
    for (s32 i = 0; i < 28; i++) {
        if (!strcmp((const char *)&label, warpGate_stages[i].label))
            warpGate_newestStage = i;
        const char *stage = warpGate_stages[i].name;
        table = getGameValues();
        result = D_006F85E0;
        Variables_getText(keyPtr, table, &result);
        if (!strcmp((const char *)keyPtr, stage))
            warpGate_stage = i;
    }
    void *currentTable = getGameValues();
    result = D_006F8600;
    Variables_getText(keyPtr, currentTable, &result);
    if (emptyLongName(key))
        warpGate_stage = warpGate_newestStage;
    if (warpGate_newestStage == 27 && !gameProgress_hasCaughtAllMonkeys())
        --warpGate_newestStage;
    warpGate_stageRow->selected = warpGate_stage;
    StepRunner_start(warpGate_step, warpGate_approach);
    warpGate_isFinished = false;
    self->active = true;
}
