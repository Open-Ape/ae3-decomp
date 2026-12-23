/* Constructor of the puzzle panel: set up its fade and position, start its three animations and place the selection
   cursor on each numbered cell. Retail keeps a base-object and a complete-object copy. */
#include "m2c_ee_packed.h"

struct PointLane;
struct Point {
    u128 q;
    PointLane operator[](s32 i);
};
struct PointLane {
    Point *p;
    s32 i;
    PointLane(Point *p, s32 i) : p(p), i(i) {}
    operator f32() const;
};
inline PointLane Point::operator[](s32 i) { return PointLane(this, i); }
inline PointLane::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar, in the register of the shifted value. */
    asm("sll %0,%1,0" : "=r"(f) : "0"(t));
    return f;
}

/* Layouts inferred from the initialization stores, the widget calls and the selection lookup. */
struct Name {
    /* matching device: the unions keep the name stores ahead of the later cursor read. */
    union { s128 lo; char text[16]; };
    union { s128 hi; char tail[16]; };
    Name() { lo = 0; hi = 0; }
};
struct Clip { f32 pad[2], length; };
struct Widget {
    u8 pad0[35];
    bool looping;
    u8 pad24[8];
    f32 start, duration;
    u8 pad34[60];
    f32 left, pad74, right;
    u8 pad7C[12];
    Clip **clip;
};
struct Cursor {
    u8 pad0[64];
    Name sound;
    u8 pad60[408];
    s32 columns, mode;
    f32 speed;
};
struct Manager { s32 field0; Cursor *cursor; };
struct Screen { u8 pad[276]; Manager *manager; };
struct PuzzlePanel {
    void *vtable;
    u8 pad4[92];
    Screen *screen;
    u8 pad64[204];
    s32 handle, selected;
    const char *name;
    bool opened;
    f32 alpha, step, scale;
    s32 timer, frame;
    bool closing;
    s128 position;
    s32 result;
    PuzzlePanel(s32 first, s32 count, const char *title, s32 kind, Screen *screen, const char *name);
};

extern "C" {
extern char D_006AFF20[];
extern const char D_006F0A70[], D_006F0C50[], D_006F0C70[];
/* matching device: the definition takes the screen as a plain word. */
void func_0052A418(PuzzlePanel *, s32, s32, const char *, s32, Screen *);
Widget *func_002A8FFC(Manager *, const char *);
Widget *func_002A8F60(Manager *, const Name &);
void func_002A8930(Widget *, s32);
void func_002A89E8(Widget *, s32);
/* matching device: returning the name by value gives both keys one stack slot. */
Name Octaword_fromText(const char *);
s32 func_00292F10();
void func_002A8298(Cursor *, s32, s32);
s32 sprintf(char *, const char *, ...) throw();
s32 func_0038E4BC(Clip **, const char *);
u128 func_0038EE1C(Clip **, s32, s32);
/* matching device: the definition takes the cursor as a plain word. */
void func_002A8238(Cursor *, s32, f32, f32);
void func_00296C8C(PuzzlePanel *);
}

/* matching device: pack the scalar bit patterns into pairs before the final row. */
static inline __attribute__((always_inline)) s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

static inline void play(Widget *widget)
{
    f32 start = 1.0f;
    f32 duration = (*widget->clip)->length - start;
    widget->start = start;
    widget->duration = duration;
}

PuzzlePanel::PuzzlePanel(s32 first, s32 count, const char *title, s32 kind, Screen *screen, const char *name)
{
    func_0052A418(this, first, count, title, kind, screen);
    vtable = D_006AFF20;
    handle = 0;
    selected = -1;
    this->name = name;
    opened = false;
    timer = 0;
    frame = 0;
    closing = false;
    alpha = 1.0f;
    step = 0.05f;
    scale = 1.0f;
    position = pack(256.0f, 88.0f, 1.0f, 1.0f);
#ifndef VERSION_SCPS_15096
    Manager *manager = screen->manager;
#endif
    if (count == 50) {
        position = pack(256.0f, 48.0f, 1.0f, 1.0f);
#ifdef VERSION_SCPS_15096
        Widget *widget = func_002A8FFC(screen->manager, D_006F0C50);
#else
        Widget *widget = func_002A8FFC(manager, D_006F0C50);
#endif
        if (widget)
            widget->right = widget->left = -0.09f;
    }
#ifdef VERSION_SCPS_15096
    Manager *manager = screen->manager;
#endif
    Widget *widget = func_002A8FFC(this->screen->manager, D_006F0C50);
    if (widget) {
        func_002A8930(widget, 1);
        play(widget);
    }
    widget = func_002A8F60(manager, Octaword_fromText(D_006F0A70));
    func_002A8930(widget, 1);
    func_002A89E8(widget, 0);
    play(widget);
    widget = func_002A8F60(manager, Octaword_fromText(this->name));
    func_002A8930(widget, 1);
    widget->looping = false;
    func_002A89E8(widget, 7);
    play(widget);
    s32 column = 0;
#ifndef VERSION_SCPS_15096
    if (kind == 7)
        column = func_00292F10();
#endif
    func_002A8298(manager->cursor, count, column);
    manager->cursor->columns = 10;
    manager->cursor->sound = Name();
    manager->cursor->mode = 2;
    manager->cursor->speed = 0.4f;
    for (s32 i = 0; i < count; i++) {
        char text[64];
        Point point;
        sprintf(text, D_006F0C70, i + 1);
        point.q = func_0038EE1C(widget->clip, func_0038E4BC(widget->clip, text), 4);
        func_002A8238(manager->cursor, i, point[0], point[1]);
    }
    func_00296C8C(this);
    result = 0;
}

/* Base-object and complete-object copies of the constructor. */
extern "C" void func_00296378(PuzzlePanel *) __attribute__((alias("_ZN11PuzzlePanelC2EiiPKciP6ScreenS1_")));
extern "C" void func_002966C0(PuzzlePanel *) __attribute__((alias("_ZN11PuzzlePanelC1EiiPKciP6ScreenS1_")));
