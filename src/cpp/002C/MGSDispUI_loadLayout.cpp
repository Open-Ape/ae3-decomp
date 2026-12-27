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
extern Loader *boss_cutinLoader;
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

extern "C" {
s32 Layout_findPictureOrFirst(Model *, const char *);
void Layout_setPictureTextureFrame(Model *, s32, f32);
void Layout_setOffset(Model *, f32, f32);
extern const char D_006FA058[], D_006FA068[];

struct Owner_002C3568 {
    u8 pad[0x20];
    s32 index, field24;
    Model *model;
};

/* Loads the layout of a picture that is shown for a short time and chooses which of its textures appears; returns -1
 * if the layout is missing. */
s32 MGSDispUI_loadLayout(Owner_002C3568 *self, const char *name, const char *part, s32 mode, f32 x, f32 y, f32 value)
{
    s32 id = LayoutFinder_find(GetLoader(), name, D_006FA058, D_006FA068);
    if (!id)
        return -1;
    Model *m = new Model;
    self->model = m;
    if (!m)
        return -1;
    Layout_setFile(m, id);
    Layout_createSprites(m, mode);
    Layout_clearFlags(m, 4);
    self->index = Layout_findPictureOrFirst(m, part);
    self->field24 = 0;
    Layout_setPictureTextureFrame(m, self->index, value);
    Layout_setOffset(m, x, y);
    return 0;
}
}
