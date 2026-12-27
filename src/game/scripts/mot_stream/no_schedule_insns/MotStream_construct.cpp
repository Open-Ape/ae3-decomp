/* matching device: built without the first pass that moves instructions. */
#include "game/scripts/mot_stream.h"

using simd::Octaword;

/* matching device: a macro, so that the offsets of the fields go into the stores. */
#define MAKE_EMPTY(vector) \
    ((vector).first = 0, (vector).last = 0, (vector).limit = 0)

extern "C" {

void DemoChunkHandler_construct_base(MotStreamChunkHandler *handler);     /* constructor of the base of the handlers */
extern const void *const MotStreamChunkHandler_vtable[];
void setName(Octaword *out, const char *text) asm("Octaword_fromText");
void CamSwitchTrack_construct(CamSwitchTrack *track, const u8 *allocator);

/* An empty demo with the settings that hold when the script does not change them. */
void MotStream_construct_base(MotStream *self, const char *name)
{
    /* matching device: an unused local keeps the 112 spare bytes of stack (the allocators of the vectors). */
    u8 allocators[0x70];

    setName(&self->name, name);
    MAKE_EMPTY(self->actors);
    DemoChunkHandler_construct_base(&self->handler);
    self->handler.vtable = MotStreamChunkHandler_vtable;
    MAKE_EMPTY(self->cameras);
    MAKE_EMPTY(self->cuts);
    self->camera = 0;
    self->time = 0.0f;
    MAKE_EMPTY(self->effects);
    MAKE_EMPTY(self->faces);
    MAKE_EMPTY(self->lights);
    MAKE_EMPTY(self->values);
    MAKE_EMPTY(self->planes);
    self->fog = 0;
    DemoScript_construct(&self->script);
    self->isGallery = false;
    self->handler.active = true;
    self->frame = 0;
    self->playerWeapon = WEAPON_PRESENT;
    self->blackInTime = 1.0f;
    self->whiteOutTime = 0.8f;
    self->bgmStartTime = -1.0f;
}

void MotStream_construct(MotStream *self, const char *name)
{
    /* matching device: an unused local keeps the 112 spare bytes of stack (the allocators of the vectors). */
    u8 allocators[0x70];
    u8 allocator;

    setName(&self->name, name);
    MAKE_EMPTY(self->actors);
    DemoChunkHandler_construct_base(&self->handler);
    self->handler.vtable = MotStreamChunkHandler_vtable;
    MAKE_EMPTY(self->cameras);
    allocator = 0;
    CamSwitchTrack_construct(&self->cuts, &allocator);
    self->camera = 0;
    self->time = 0.0f;
    MAKE_EMPTY(self->effects);
    MAKE_EMPTY(self->faces);
    MAKE_EMPTY(self->lights);
    MAKE_EMPTY(self->values);
    MAKE_EMPTY(self->planes);
    self->fog = 0;
    DemoScript_construct(&self->script);
    self->isGallery = false;
    self->handler.active = true;
    self->frame = 0;
    self->playerWeapon = WEAPON_PRESENT;
    self->blackInTime = 1.0f;
    self->whiteOutTime = 0.8f;
    self->bgmStartTime = -1.0f;
}

}
