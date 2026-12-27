#include "common.h"

typedef struct {
    void *vtbl;
} Callback;

extern u8 MGSCameraPlaceVisitor_vtable[];
extern void *stagePlaceholders;
void PlaceholderTable_visit(void *, Callback *);

/* Makes the camera zones of the stage, each with the path of its camera, from the placeholders when the player is made. */
void mgsCamera_addZonesFromPlaces(void) {
    Callback cb;
    cb.vtbl = MGSCameraPlaceVisitor_vtable;
    PlaceholderTable_visit(stagePlaceholders, &cb);
}
