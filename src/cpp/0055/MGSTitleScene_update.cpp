#include "common.h"
#include "game/mgs/MGSTitleScene.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Backup { s32 fields[2]; };

extern "C" {
extern const Name D_00701330, D_00701350, D_00701370, D_00701390;
extern s8 D_0072D4D8;
extern Backup *D_0072D4D0;
s32 playStatus_resetGame();
s32 mgsPlayStatus_beginGameCurrent();
s32 MGSCodecScene_create();
void *getGameValues();
Name Variables_getText(void *, const Name &);
s32 createStageSceneAt(Name, Name);
void music_endAll();
void _ZN16PlayStatusBackup8_restoreEb(Backup *, bool);
void PlayStatusBackup_destruct(Backup *);
void _ZdlPv(void *);
#ifdef VERSION_SCPS_15096
void mgsSoundSlot_unload();
#else
void mgsSounds_unload();
#endif
void fontFiles_onPlayModeChosen(s32);
void stickInputs_update();
void mgsTasks_update(void *);
void *getSceneManager();
void SceneManager_draw(void *);
void spriteLayers_draw();
}

struct BackupPtr {
    Backup *p;
    void reset()
    {
        Backup *old = p;
        if (old) {
            PlayStatusBackup_destruct(old);
            _ZdlPv(old);
        }
        p = 0;
    }
};

static inline BackupPtr &backup()
{
    if (!D_0072D4D8) {
        D_0072D4D8 = 1;
        D_0072D4D0 = 0;
    }
    return *(BackupPtr *)&D_0072D4D0;
}

static inline Name lookup(void *table, const Name &text)
{
    Name key(text);
    return Variables_getText(table, key);
}

/* Runs the title screen each frame; returns the scene for a new game, the last area or the travel station when the
 * menu asks for it, else none. */
extern "C" s32 MGSTitleScene_update(MGSTitleScene *self)
{
    if ((bool)(self->flags & 1)) {
        self->flags &= ~1;
        playStatus_resetGame();
        mgsPlayStatus_beginGameCurrent();
        return MGSCodecScene_create();
    }
    if (self->flags & 2) {
        self->flags &= ~2;
        void *table = getGameValues();
        return createStageSceneAt(lookup(table, D_00701350), lookup(table, D_00701330));
    }
    if (self->flags & 4) {
        self->flags &= ~4;
        music_endAll();
        BackupPtr &b = backup();
        if (b.p) {
            _ZN16PlayStatusBackup8_restoreEb(b.p, false);
            b.reset();
        }
#ifdef VERSION_SCPS_15096
        mgsSoundSlot_unload();
#else
        mgsSounds_unload();
#endif
        fontFiles_onPlayModeChosen(3);
        return createStageSceneAt(D_00701390, D_00701370);
    }
    stickInputs_update();
    mgsTasks_update(self->object);
    SceneManager_draw(getSceneManager());
    spriteLayers_draw();
    return 0;
}
