/* matching device: -fforce-addr keeps the base of the seven rows in a saved register. */
#include "common.h"

struct PanelLane {
    u128 *p;
    s32 i;
    void bind(u128 &v, s32 index) { p = &v; i = index; }
    operator f32() const;
};

inline PanelLane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(*p));
    f32 f;
    /* matching device: only X reuses the shifted word for the scalar transfer. */
    if (i == 0)
        asm("sll %0,%1,0" : "=r"(f) : "0"(t));
    else
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Inferred from the allocations, initialization stores and group calls. */
struct Layout { u8 pad[8]; f32 length; };
struct Group {
    /* matching device: the layout and background handles share a pointer type for store ordering. */
    void *layout;
    void *data, *slots;
    s32 field0C, field10, field14, field18;
    Group()
    {
        layout = 0;
        slots = 0;
        data = 0;
        field0C = 0;
        field10 = 0;
        field14 = 0;
    }
};
struct Cursor { u8 data[0x60]; };
struct GroupLoader {};

extern "C" {
extern GroupLoader *boss_cutinLoader;
s32 LayoutFinder_find(void *, const char *, const char *, const char *);
void Layout_setFile(Group *, s32);
void Layout_createSprites(Group *, s32);
void Layout_clearFlags(Group *, s32);
void Layout_visitPictures(Group *);
void Layout_setOffset(Group *, f32, f32);
s32 Layout_findPictureOrFirst(Group *, const char *);
void MenuPointer_construct(Cursor *);
#ifdef VERSION_SCPS_15096
void MenuPointer_load(Cursor *, s32);
#else
void MenuPointer_load(Cursor *, s32, const char *, const char *);
#endif
void MenuPointer_show(Cursor *, s32);
u128 Layout_getPicturePoint(Group *, s32, s32);
void MenuPointer_moveTo(Cursor *, f32, f32, f32);
}

static inline GroupLoader *reader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new GroupLoader;
    return boss_cutinLoader;
}

/* Inferred from the seven rows, the scrolling bounds and the cursor calls. */
struct Panel {
    void *background;
    f32 length;
    Group *rows[7];
    s16 left[7], right[7];
    s32 mode, id, row, scroll;
    s16 slots[6];
    Cursor *target;

    Group *back() const { return static_cast<Group *>(background); }
};

extern "C" void FilmListMenu_showTexts(Panel *, s32);

extern "C" {
extern const char D_006C5D40[], D_006C5D48[], D_006C5D60[], D_006C5D68[];
extern const char D_006C5D78[], D_006C5D88[], D_006C5D90[], D_006C5DA8[], D_006C5DB0[];
void Layout_setTextureMode(Group *, s32);
void Layout_setPictureFrame(Group *, s32, f32);
void MenuPointer_fadeTo(Cursor *, f32, f32);
}

static inline void setupBackground(Group *group, s32 id, const char *name, const char *path)
{
    Layout_setFile(group, LayoutFinder_find(reader(), name, path, D_006C5D60));
    Layout_createSprites(group, id);
}

/* Opens the list of films with seven rows, background and pointer; mode 0 is the theater, 1 the studio, 2 the choice
 * for saving, 3 a question. */
extern "C" void FilmListMenu_load(Panel *self, s32 mode, s32 id)
{
    self->row = 0;
    self->id = id;
    self->scroll = 0;
    self->background = new Group;
    self->mode = mode;
    Group *bg = self->back();
    /* matching device: separate cases retain the individual mode comparisons. */
    switch (mode) {
    case 0:
        setupBackground(bg, id, D_006C5DA8, D_006C5D90);
        break;
    case 1:
        setupBackground(bg, id, D_006C5DB0, D_006C5D48);
        break;
    case 2:
        setupBackground(bg, id, D_006C5DB0, D_006C5D48);
        break;
    case 3:
        setupBackground(bg, id, D_006C5DB0, D_006C5D48);
        break;
    }
    Layout_clearFlags(self->back(), 12);
    Layout_setTextureMode(self->back(), 5);
    Layout_visitPictures(self->back());
    self->length = static_cast<Layout *>(self->back()->layout)->length - 1.0f;
    s32 key = Layout_findPictureOrFirst(self->back(), D_006C5D40);
    Layout_setPictureFrame(self->back(), key, self->length);

    for (s32 i = 0; i < 7; i++) {
        self->rows[i] = new Group;
        Group *group = self->rows[i];
        Layout_setFile(group, LayoutFinder_find(reader(), D_006C5D68, D_006C5D48, D_006C5D60));
        Layout_createSprites(group, id);
        Layout_clearFlags(self->rows[i], 12);
        Layout_setTextureMode(self->rows[i], 5);
        Layout_setOffset(self->rows[i], -0.18f, i * 0.08f + (-0.248f));
        self->left[i] = -1;
        self->right[i] = -1;
    }
    self->slots[5] = self->slots[4] = self->slots[3] =
        self->slots[2] = self->slots[1] = self->slots[0] = -1;

    Cursor *cursor = new Cursor;
    MenuPointer_construct(cursor);
    self->target = cursor;
#ifdef VERSION_SCPS_15096
    MenuPointer_load(cursor, id);
#else
    MenuPointer_load(cursor, id, D_006C5D88, D_006C5D78);
#endif
    PanelLane y, x;
    u128 point = Layout_getPicturePoint(self->rows[self->row], 0, 0);
    y.bind(point, 1);
    x.bind(point, 0);
    MenuPointer_moveTo(self->target, x, y + 0.02f, 0.1f);
    MenuPointer_fadeTo(self->target, 1.0f, 1.0f);
    MenuPointer_show(self->target, 1);
    FilmListMenu_showTexts(self, 1);
}
