#include "common.h"

struct Group {
    void *data;
    s32 a, b, c, d, e, f;
    Group() { data = 0; b = 0; a = 0; c = 0; d = 0; e = 0; }
};
struct Ui {
    Group *group;
    s32 pad;
    s32 handles[8];
    s32 index;
    f32 speed;
};
extern "C" {
void Layout_visitPictures(Group *);
void Layout_setFile(Group *, void *);
void Layout_createSprites(Group *, s32);
void Layout_clearFlags(Group *, s32);
void Layout_setTextureMode(Group *, s32);
s32 Layout_findPictureOrFirst(Group *, const char *);
void *LayoutFinder_find(void *, const char *, const char *, const char *);
extern void *boss_cutinLoader;
extern const char D_006F8650[];
extern const char D_006F8660[];
extern const char D_006F8D28[];
extern const char D_006F8D30[];
extern const char D_006F8D40[];
extern const char D_006F8D50[];
extern const char D_006F8D60[];
extern const char D_006F8D70[];
extern const char D_006F8D78[];
extern const char D_006F8D88[];
extern const char D_006F8D98[];
}

/* Loads the help that shows the buttons for time attack and free play in the travel station and finds its eight parts. */
extern "C" void StageModeHelp_construct(Ui *self)
{
    Group *g = new Group;
    self->group = g;
    if (!boss_cutinLoader)
        boss_cutinLoader = ::operator new(1);
    Layout_setFile(g, LayoutFinder_find(boss_cutinLoader, D_006F8D28, D_006F8650, D_006F8660));
    Layout_createSprites(g, 15);
    Layout_clearFlags(self->group, 12);
    Layout_setTextureMode(self->group, 5);
    Layout_visitPictures(self->group);
    self->handles[0] = Layout_findPictureOrFirst(self->group, D_006F8D30);
    self->handles[1] = Layout_findPictureOrFirst(self->group, D_006F8D40);
    self->handles[2] = Layout_findPictureOrFirst(self->group, D_006F8D50);
    self->handles[3] = Layout_findPictureOrFirst(self->group, D_006F8D60);
    self->handles[4] = Layout_findPictureOrFirst(self->group, D_006F8D70);
    self->handles[5] = Layout_findPictureOrFirst(self->group, D_006F8D78);
    self->handles[6] = Layout_findPictureOrFirst(self->group, D_006F8D88);
    self->handles[7] = Layout_findPictureOrFirst(self->group, D_006F8D98);
    self->index = 0;
    self->speed = 1.0f;
}
