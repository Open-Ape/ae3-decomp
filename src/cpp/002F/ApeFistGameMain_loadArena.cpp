/* Scene: when the selected entry changed, replace the label object with one for the new entry. */
#include "common.h"

struct Name {
    u128 a, b;
};

struct PackDirectory {
    ~PackDirectory() throw();
};

extern "C" {
extern const Name D_00702070;
extern char D_00695470[][0x80];
void *getSceneManager(void) throw();
void *SceneManager_create(void *, const Name &) throw();
void PackDirectory_construct(PackDirectory *o, const char *name) throw();
void scene_loadFiles(PackDirectory *o) throw();
}
void operator delete(void *) throw();

struct Scene {
    u8 pad0[0xD3C];
    s32 sel;
    s32 shown;
    PackDirectory *label;
};

extern "C" void ApeFistGameMain_loadArena(Scene *self)
{
    if (self->sel != self->shown) {
        delete self->label;
        const Name &n = Name(D_00702070);
        SceneManager_create(getSceneManager(), n);
        PackDirectory *o = (PackDirectory *)operator new(0x40);
        PackDirectory_construct(o, D_00695470[self->sel]);
        self->label = o;
        scene_loadFiles(o);
        self->shown = self->sel;
    }
}
