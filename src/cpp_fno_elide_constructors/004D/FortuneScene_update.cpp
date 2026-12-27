/* matching device: -fno-elide-constructors loads both name pairs before their stack stores. */
#include "common.h"

struct Name {
    u128 words[2];
};

extern "C" {
extern char D_006DC8F8[], D_006DC9E0[];
extern const Name D_006DC9A0, D_006DC9C0;
void profiler_beginSection(void *, u32);
void profiler_endSection(void *);
s32 TaskList_update(void *);
void *createStageSceneAt(u128 *, u128 *);
void *LoadScreen_create(s32);
void spriteLayers_draw();
void ***getSceneManager();
void SceneManager_draw(void *);

/* Runs and draws the fortune telling for one frame; when it has ended, returns the travel station as the next scene. */
void *FortuneScene_update(void **self)
{
    profiler_beginSection(D_006DC8F8, 0x80000080);
    if (!TaskList_update(self[2])) {
        Name a = D_006DC9A0, b = D_006DC9C0;
#ifdef VERSION_SCPS_15096
        return createStageSceneAt(b.words, a.words);
#else
        return LoadScreen_create((s32)createStageSceneAt(a.words, b.words));
#endif
    }
    profiler_endSection(D_006DC8F8);
    profiler_beginSection(D_006DC9E0, 0x80000080);
    spriteLayers_draw();
    profiler_endSection(D_006DC9E0);
    SceneManager_draw(getSceneManager());
    return 0;
}
}
