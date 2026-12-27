#include "common.h"

/* Layout inferred from the destructor, the two players and the eight-entry playback loop. */
extern "C" {
void Layout_clear(void *) throw();
void Layout_destruct(void *) throw();
void StageClearMark_destruct(void *) throw();
void MonkeyCount_destruct(void *) throw();
void StageTitle_destruct(void *) throw();
void BestTime_destruct(void *) throw();
void StageModeHelp_destruct(void *) throw();
void StageArrows_destruct(void *) throw();
void PackDirectory_destruct(void *) throw();
}

struct Inner { ~Inner() { Layout_destruct(this); } };
struct Holder { Inner *p; ~Holder() { Layout_clear(p); delete p; } };
struct T1 { ~T1() { StageClearMark_destruct(this); } };
struct T2 { ~T2() { MonkeyCount_destruct(this); } };
struct T3 { ~T3() { StageTitle_destruct(this); } };
struct T4 { ~T4() { BestTime_destruct(this); } };
struct T5 { ~T5() { StageModeHelp_destruct(this); } };
struct T6 { ~T6() { StageArrows_destruct(this); } };
struct Scene { ~Scene() { PackDirectory_destruct(this); } };
struct Player { u8 data[0x18]; };
struct Table {
    Player players[2];
    bool done[2];
    void *entries[8];
    char text[32];
    s32 next, timer, index, state;
    f32 alpha;
};
struct Menu {
    void *vt;
    u8 pad4;
    bool enabled;
    Scene *scene;
    u8 padC[0x34];
    bool active;
    s32 key, current, pending, previous;
};
struct Cursor { void *data; };
struct Name { u128 lo, hi; };

extern "C" {
extern Holder *warpGate_stageRow;
extern T1 *warpGate_clearMark;
extern T2 *warpGate_monkeyCount;
extern T3 *warpGate_stageTitle;
extern T4 *warpGate_bestTime;
extern T5 *warpGate_modeHelp;
extern T6 *warpGate_arrows;
extern Table *warpGate_preview;
extern s32 warpGate_step, warpGate_stage;
extern bool warpGate_isApproaching, warpGate_isFinished;
extern const Name D_006F8510;
extern const char D_006F8530[], D_006F8540[];
extern char warpGate_stages[][64];
void WarpGateScreen_updateCamera(Menu *);
void StepRunner_run(void *);
void *getGameValues();
void Variables_setText(void *, const Name *, const char *);
void spriteLayers_delete(s32);
void StepRunner_stop(void *);
void MemoryManager_popGroup();
void *fileReader();
void *FileReader_getChunk(void *, s32, s32);
void ArchiveReader_construct(Cursor *, void *);
void ArchiveReader_removeResources(Cursor *);
s32 FileReader_releaseChunk(void *, s32, s32);
void ArchiveReader_destruct(Cursor *);
void FileReader_requestChunk(void *, s32, s32);
void *getSceneManager();
void *SceneManager_getFirst(void *);
void Octaword_fromText(Name *, const char *);
void *Scene_findModel(void *, const Name *);
u8 Model_replaceTexture(void *, const Name *, const Name *);
void ArchiveReader_addResources(Cursor *);
void *ArchiveReader_getIpcData(Cursor *, s32);
void Ipicture_startDecoding(Player *, void *);
const Name *ArchiveReader_getTexture(Cursor *, s32);
void StagePreview_update(Table *);
}

/* Every frame: moves the camera, runs the current step of the menu, closes it when finished, and loads the preview
 * pictures of the newly chosen stage. */
extern "C" void WarpGateScreen_update(Menu *self)
{
    Name name, key;
    Cursor old, next;
    if (!warpGate_isApproaching)
        WarpGateScreen_updateCamera(self);
    if (!self->enabled)
        return;

    StepRunner_run(&warpGate_step);
    void *state = getGameValues();
    Name *copy = &name;
    *copy = D_006F8510;
    Variables_setText(state, copy, warpGate_stages[warpGate_stage]);
    if (warpGate_isFinished) {
        delete warpGate_stageRow;
        delete warpGate_clearMark;
        delete warpGate_monkeyCount;
        delete warpGate_stageTitle;
        delete warpGate_bestTime;
        delete warpGate_modeHelp;
        delete warpGate_arrows;
        spriteLayers_delete(15);
        StepRunner_stop(&warpGate_step);
        delete self->scene;
        MemoryManager_popGroup();
        self->active = false;
        self->enabled = false;
        warpGate_isFinished = false;
    }

    void *mgr = fileReader();
    if (self->previous >= 0) {
        Cursor *c = &old;
        ArchiveReader_construct(c, FileReader_getChunk(mgr, self->key, self->previous));
        ArchiveReader_removeResources(c);
        FileReader_releaseChunk(mgr, self->key, self->previous);
        self->previous = -1;
        ArchiveReader_destruct(c);
    }
    if (self->pending < 0) {
        if (self->current != warpGate_stage) {
            self->pending = warpGate_stage;
            FileReader_requestChunk(mgr, self->key, self->pending);
            void *root = SceneManager_getFirst(getSceneManager());
            Octaword_fromText(&name, D_006F8530);
            void *item = Scene_findModel(root, &name);
            Octaword_fromText(&key, D_006F8540);
            Octaword_fromText(&name, D_006F8540);
            Model_replaceTexture(item, &key, &name);
            Table *table = warpGate_preview;
            table->done[1] = table->done[0] = true;
        }
    } else if (self->pending != self->current && FileReader_getChunk(mgr, self->key, self->pending)) {
        Cursor *c = &next;
        ArchiveReader_construct(c, FileReader_getChunk(mgr, self->key, self->pending));
        ArchiveReader_addResources(c);
        for (s32 i = 0; i < 8; ++i) {
            Table *table = warpGate_preview;
            void *entry = ArchiveReader_getIpcData(c, i);
            /* matching device: add the byte offset to the table base before the field displacement. */
            *(void **)((u8 *)table->entries + (i << 2)) = entry;
            table->next = 2;
            table->index = 0;
            table->timer = 0;
            table->state = 0;
            table->alpha = 1.0f;
        }
        Table *first = warpGate_preview;
        Ipicture_startDecoding(&first->players[0], first->entries[0]);
        first->done[0] = false;
        Table *second = warpGate_preview;
        Ipicture_startDecoding(&second->players[1], second->entries[1]);
        second->done[1] = false;
        void *root = SceneManager_getFirst(getSceneManager());
        Octaword_fromText(&key, D_006F8530);
        void *item = Scene_findModel(root, &key);
        Octaword_fromText(&key, D_006F8540);
        Model_replaceTexture(item, &key, ArchiveReader_getTexture(c, 0));
        self->previous = self->current;
        self->current = self->pending;
        self->pending = -1;
        ArchiveReader_destruct(c);
    }
    StagePreview_update(warpGate_preview);
}
