/* matching device: -fforce-addr keeps the panel base first in the indexed loads. */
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

struct Group;
struct Cursor;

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

struct Name { u128 a, b; };
extern "C" {
extern char menuKeys[];
extern void *D_006A5AAC;
extern Name D_006C5FD0, D_006C5FF0, D_006C6010, D_006C6030;
void *MenuKeys_get(void *, s32);
s32 FilmList_getCount(void *);
s32 sound_play(const Name &);
u128 Layout_getPicturePoint(Group *, s32, s32);
void MenuPointer_moveTo(Cursor *, f32, f32, f32);
}

static inline void moveCursor(Panel *self, PanelLane &y, PanelLane &x)
{
    u128 point = Layout_getPicturePoint(self->rows[self->row], 0, 0);
    y.bind(point, 1);
    x.bind(point, 0);
    MenuPointer_moveTo(self->target, x, y + 0.02f, 0.3f);
}

/* Moves the pointer up or down and scrolls the list of films; returns 1 when the player accepts the selected film. */
extern "C" s32 FilmListMenu_readKeys(Panel *self)
{
    Name sound;
    /* matching device: give each direction its own pair of lane references. */
    PanelLane downY, downX, upY, upX;
    char *pad = menuKeys;
    if ((s32)MenuKeys_get(pad, 0) == 5)
        return 1;
    if ((s32)MenuKeys_get(pad, 0) == 6)
        return 0;

    if ((s32)MenuKeys_get(pad, 4) == 2) {
        if (self->row >= FilmList_getCount(D_006A5AAC) - 1) {
            self->row = FilmList_getCount(D_006A5AAC) - 1;
        } else if (self->row == 6) {
            void *list = D_006A5AAC;
            if (self->scroll + 6 < FilmList_getCount(list) - 1) {
                sound = D_006C5FD0;
                sound_play(sound);
                self->scroll++;
                FilmListMenu_showTexts(self, 1);
            }
        } else {
            sound = D_006C5FF0;
            sound_play(sound);
            self->row++;
            FilmListMenu_showTexts(self, 0);
        }
        moveCursor(self, downY, downX);
    } else if ((s32)MenuKeys_get(pad, 4) == 1) {
        if (self->row == 0) {
            if (self->scroll != 0) {
                sound = D_006C6010;
                sound_play(sound);
                self->scroll--;
                FilmListMenu_showTexts(self, 1);
            }
        } else {
            sound = D_006C6030;
            sound_play(sound);
            self->row--;
            FilmListMenu_showTexts(self, 0);
        }
        moveCursor(self, upY, upX);
    }
    return 0;
}
