#include "common.h"

void PlaceholderTable_visit(s32, void *);

extern u8 MGSGeneratorPlaceVisitor_vtable[];
extern s32 stagePlaceholders;

typedef struct {
    void *vtable;
    void *sender;
} Message;

typedef struct {
    u8 pad[0x140];
    s32 f140, f144;
} Object;

/* Collects the places where guards can appear and the boxes that belong to them, at the start of an area. */
void MGSGeneratorAreas_construct(Object *self)
{
    Message m;
    s32 i = 15;
    while (i--) {
    }
    m.sender = self;
    m.vtable = MGSGeneratorPlaceVisitor_vtable;
    self->f144 = 0;
    self->f140 = 0;

    PlaceholderTable_visit(stagePlaceholders, &m);
}

