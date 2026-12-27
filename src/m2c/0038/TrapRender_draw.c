#include "common.h"
#include "game/entity/parts.h"
#include "game/objects/TrapRender.h"

/* Inferred from a counted array at offset 4 and calls through slot two. */
typedef struct { s32 count; Entity *items[]; } List;

extern const s128 D_0071CE70; /* "iTrapRender" */
extern char D_0071CE80[];
void profiler_beginSection(const char *, u32);
void profiler_endSection(const char *);
void trapRender_beginRopes(void);
void trapRender_endRopes(void);
void trapRender_drawObject(void *);

/* The draw pass of the scene: draws all objects that have entered themselves in this frame, with one texture for all. */
void TrapRender_draw(TrapRender *self)
{
    s32 i;
    profiler_beginSection(D_0071CE80, 0x80C0C000);
    if (((List *)self->unknown_4)->count > 0) {
        trapRender_beginRopes();
        for (i = 0; i < ((List *)self->unknown_4)->count; ++i) {
            /* matching device: add the byte index before skipping the count. */
            u8 *row = (u8 *)(List *)self->unknown_4 + i * sizeof(Entity *);
            Entity *item = *(Entity **)(row + sizeof(s32));
            trapRender_drawObject(item->vtable->query(item, D_0071CE70));
        }
        trapRender_endRopes();
    }
    profiler_endSection(D_0071CE80);
}
