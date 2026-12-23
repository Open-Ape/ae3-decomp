/* The constructor of the text style. */
#include "text_panel.h"

static inline TextName emptyName()
{
    TextName n;
    n.lo = 0;
    n.hi = 0;
    return n;
}

extern "C" {
void func_001E3F04(TextStyle *);
void func_001E3CE4(TextStyle *, TextName);
}

/* The two versions set the same defaults, but for the spacing and the gap, and they store them in another order.
   matching device: the shared body has to be expanded in both copies of the constructor. */
#ifdef VERSION_SCPS_15096
static inline __attribute__((always_inline)) void setDefaults(TextStyle *p)
{
    p->dx = 0.0f;
    p->height = p->width = 32.0f;
    p->sizeY = p->sizeX = 0.7f;
    p->scaleY = p->scaleX = 1.0f;
    p->readingScale = 1.0f;
    p->nextPageX = p->nextPageY = 0.9f;
    p->nextPagePlace.lo = 0;
    p->nextPagePlace.hi = 0;
    p->x = 10.0f;
    p->y = 50.0f;
    p->spacing = 2.0f;
    p->leading = 8.0f;
    p->field12A = 3;
    p->source = 1;
    p->rate = 5.0f;
    p->fadeStart = 255;
    p->dy = 0;
    p->blinks = false;
    p->file = 0;
    p->centred = false;
    p->readingX = 0.0f;
    p->fadeStep = 0;
    p->colorChanged = 0;
    p->readingY = 0.0f;
    p->readingSpacing = 1.0f;
    p->offsetX = p->offsetY = p->dx;
    p->name = emptyName();
    func_001E3F04(p);
}
#else
static inline __attribute__((always_inline)) void setDefaults(TextStyle *p)
{
    p->spacing = 0.0f;
    p->scaleY = p->scaleX = 1.0f;
    p->height = p->width = 32.0f;
    p->readingScale = 1.0f;
    p->sizeY = p->sizeX = 0.7f;
    p->nextPageX = p->nextPageY = 0.9f;
    p->nextPagePlace.lo = 0;
    p->nextPagePlace.hi = 0;
    p->x = 10.0f;
    p->y = 50.0f;
    p->leading = 8.0f;
    p->field12A = 3;
    p->rate = 5.0f;
    p->source = 1;
    p->fadeStart = 255;
    p->dx = 0;
    p->dy = 0;
    p->blinks = false;
    p->file = 0;
    p->centred = false;
    p->gap = 0.0f;
    p->readingX = 0.0f;
    p->fadeStep = 0;
    p->colorChanged = 0;
    p->readingY = 0.0f;
    p->readingSpacing = 1.0f;
    p->offsetX = p->offsetY = p->spacing;
    p->name = emptyName();
    func_001E3F04(p);
}
#endif

/* The two functions are one constructor, emitted once for the base object and once for the complete object. */
extern "C" void func_001E3A54(TextStyle *self, TextName name)
{
    setDefaults(self);
    func_001E3CE4(self, name);
}

extern "C" void func_001E3B9C(TextStyle *self, TextName name)
{
    setDefaults(self);
    func_001E3CE4(self, name);
}
