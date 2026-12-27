#include "common.h"

/* Partial layouts inferred from the allocation and field accesses. */
struct Model {
    f32 *header;
    s32 f4, f8, fC, f10, f14, f18;

    Model()
    {
        header = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};

struct Loader { u8 pad; };

extern "C" {
/* matching device: weak binding keeps the second loader read in the branch delay slot. */
extern Loader *boss_cutinLoader __attribute__((weak));
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *);
void Layout_setFile(Model *, s32);
void Layout_createSprites(Model *, s32);
void Layout_clearFlags(Model *, s32);
}

static inline Loader *GetLoader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new Loader;
    return boss_cutinLoader;
}

struct Screen {
    u8 pad[0x20], data[0x40];
    s32 field60, field64, field68, handle;
    Model *model;
};

extern "C" {
extern const char D_006F9758[], D_006F9768[], D_006F9780[];
extern char D_006931D8[];
extern void *D_006981A8;
extern s32 D_006939A8;
void spriteLayers_create(s32, s32, s32);
void mgsGameoverScreen_findTracks(Model *, void *);
s32 SoundStream_open(const char *);
void SoundStream_play(s32);
f32 SoundConfig_scaleMgsMusicStream(void *, f32);
void SoundStream_setVolume(s32, s32);
void mgsGameoverScreen_computeDirections(Screen *);
}

/* Loads the layout of the game over screen, starts the chosen sound stream and sets the start values; returns -1 if
 * the layout is missing. */
extern "C" s32 mgsGameoverScreen_initialize(Screen *self)
{
    /* matching device: merge the success and failure results in t6. */
    register s32 result asm("t6");
    spriteLayers_create(16, 4, 8);
    Model *m = new Model;
    self->model = m;
    if (!m) {
        result = -1;
        return result;
    }
    s32 id = LayoutFinder_find(GetLoader(), D_006F9758, D_006F9768, D_006F9780);
    if (!id) {
        result = -1;
        return result;
    }
    Layout_setFile(m, id);
    Layout_createSprites(m, 16);
    Layout_clearFlags(m, 4);
    mgsGameoverScreen_findTracks(m, self->data);
    self->field60 = -16;
    self->field64 = 1;
    self->field68 = 0;
    self->handle = -1;
    if (D_006931D8[0])
        self->handle = SoundStream_open(D_006931D8);
    if (self->handle != -1) {
        SoundStream_play(self->handle);
        f32 value = SoundConfig_scaleMgsMusicStream(D_006981A8, 1.0f);
        SoundStream_setVolume(self->handle, (s32)(value * 100.0f));
    }
    if (!D_006939A8) {
        mgsGameoverScreen_computeDirections(self);
        D_006939A8 = 1;
    }
    result = 0;
    /* matching device: retain t6 up to the shared return. */
    asm("" : "+r"(result));
    return result;
}
