#include "text_panel.h"

/* Iterator over a vector of tints, compared through references as in the C++ library. */
struct Iterator {
    TextTint **p;
    Iterator() : p(0) {}
    Iterator(TextTint **const &q) : p(q) {}
    TextTint *&operator*() const { return *p; }
    Iterator operator++(int) { return Iterator(p++); }
    TextTint **const &base() const { return p; }
};
static inline bool operator!=(const Iterator &a, const Iterator &b) { return a.base() != b.base(); }
static inline Iterator begin(const TintList &list) { return Iterator(list.first); }
static inline Iterator end(const TintList &list) { return Iterator(list.last); }

extern "C" {
void func_001E7088(TextLabel *);
void func_001E7578(TextLabel *);
void func_001E71D0(TextLabel *);
void func_001E23BC(TextTint *);
void func_004CB9B4(TextPanel *);
void func_001E5DBC(TextLabel *, s32);
}

/* Is the text a plain row of letters, without commands? The Japanese version does not know source 4. */
#ifdef VERSION_SCPS_15096
#define IS_PLAIN(source) ((source) == 2)
#else
#define IS_PLAIN(source) ((source) == 2 || (source) == 4)
#endif

/* The text in each frame: counts the frame, runs the due steps, then updates the tints and the letters. */
extern "C" void func_001E7278(TextLabel *self)
{
    TextPanel *panel = self->panel;
    s32 steps = panel->stepsPerFrame;
    panel->frame++;
#ifdef VERSION_SCPS_15096
    /* matching device: keep the receiver in the argument register through the first load of the source. */
    s32 source = ((volatile TextPanel *)panel)->style.source;
    register TextLabel *arg asm("a0") = self;
    asm("" : "+r"(arg) : : "memory");
    self = arg;
#else
    panel->tintFrame++;
    panel->placeFrame++;
    s32 source = panel->style.source;
#endif
    if (source == 1 || source == 3) {
        if (!panel->instant) {
            func_001E7088(self);
        } else {
            for (s32 i = 0; i < steps; i++) {
                func_001E7088(self);
                if (self->panel->moved) {
                    func_001E7578(self);
                    self->panel->moved = false;
                }
            }
        }
    } else if (IS_PLAIN(panel->style.source)) {
        if (panel->state != 2) {
            for (s32 i = 0; i < steps; i++)
                func_001E71D0(self);
        }
    }
    Iterator i;
    for (i = begin(self->panel->tints); i != end(self->panel->tints); i++)
        func_001E23BC(*i);
    Iterator j;
    for (j = begin(self->panel->shades); j != end(self->panel->shades); j++)
        func_001E23BC(*j);
#ifdef VERSION_SCPS_15096
    func_004CB9B4(self->panel);
#else
    if (self->panel->tintFrame < 60)
        func_004CB9B4(self->panel);
#endif
    func_001E5DBC(self, 0);
    if (self->panel->moved) {
        func_001E7578(self);
        self->panel->moved = false;
    }
}
