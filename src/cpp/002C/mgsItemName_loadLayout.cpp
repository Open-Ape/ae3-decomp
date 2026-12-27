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
void Layout_setTextureMode(Model *, s32);
extern const char D_006FA908[], D_006FA8E8[], D_006FA8F8[], D_006FA918[];

struct Owner_002C4EB8 {
    u8 pad[0x30];
    Model *model;
    s32 field34;
};

/* Loads the layout for the name of an item, chooses the text by number and sets the time to 128 frames; returns -1 if
 * it is missing. */
s32 mgsItemName_loadLayout(Owner_002C4EB8 *self, s32 value)
{
    self->model = 0;
    self->field34 = 0x80;
    s32 id = LayoutFinder_find(GetLoader(), D_006FA908, D_006FA8E8, D_006FA8F8);
    if (!id)
        return -1;
    Model *m = new Model;
    self->model = m;
    if (!m)
        return -1;
    Layout_setFile(m, id);
    Layout_createSprites(m, 4);
    Layout_clearFlags(m, 4);
    Layout_setTextureMode(m, 5);
    Layout_setPictureTextureFrame(m, Layout_findPictureOrFirst(m, D_006FA918), (f32)value);
    return 0;
}
}
