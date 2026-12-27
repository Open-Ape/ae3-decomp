/* Sets up the radar display: its textures, its place on the screen and its three quads. */
#include "common.h"

/* A texture slot: the id is its first halfword. */
typedef struct { s16 id, pad; } Texture;
typedef struct { u32 xy, uv, color; } Vertex;
typedef struct {
    u8 mode, blend;
    s16 texture;
    Vertex vertices[4];
} Quad;

typedef struct {
    void *vt;
    u8 pad4[0x54];
    Quad dial;          /* 58 */
    Quad shade;         /* 8C */
    Quad mark;          /* C0 */
    s32 valueF4, valueF8;
    s32 valueFC;
    s32 x, y, radius;   /* 100 */
    f32 range;          /* 10C */
    f32 value110, value114;
    s32 value118;
    s32 textures[5];    /* 11C */
} MGSRadarEntity;

extern s32 game_tvSystem;
extern s32 pictureHeight;
extern const s32 D_00693C90[5];
extern void *MGSRadarEntity_vtable[];
extern const char D_006FBDD8[];

void Entity_construct_base(void *, const char *, s32, void *, s32);
void *getTexDb(void);
s32 TexDb_findText(void *, s32);
void MGSRadarQuad_setRect(Quad *, u16, u16, u16, u16, u16, u16, u16, u16, u32);
void spriteLayers_delete(s32);

void MGSRadarEntity_construct(MGSRadarEntity *self, void *owner, s32 valueF4, s32 valueF8)
{
    s32 i = 0;
    void *textures;
    s32 frame, dot;
#ifdef VERSION_SCPS_15096
    Quad *mark, *shade;
#else
    Quad *mark;
#endif

    Entity_construct_base(self, D_006FBDD8, sizeof(MGSRadarEntity), owner, 1);
    self->vt = MGSRadarEntity_vtable;
    textures = getTexDb();
    /* matching device: a loop made with goto, so the compiler does not give self a second register in it. */
next:
    self->textures[i] = TexDb_findText(textures, D_00693C90[i]);
    if (++i < 5)
        goto next;

    self->valueF4 = valueF4;
    self->valueF8 = valueF8;
    self->x = 200;
    self->y = 148;
    self->range = 100.0f;
    self->value118 = 0;
#ifndef VERSION_SCPS_15096
    if (game_tvSystem == 1)
        self->y = pictureHeight * 0.3303571f;
#endif
    self->radius = 48;
    self->valueFC = 32;
    self->value110 = 10.0f;
    self->value114 = 2.0f;

    frame = ((Texture *)&self->textures[0])->id;
    dot = ((Texture *)&self->textures[1])->id;
    self->dial.mode = 5;
    self->dial.blend = 0;
    self->dial.texture = frame;
    self->shade.mode = 5;
    self->shade.blend = 0;
    self->shade.texture = frame;
    self->mark.mode = 5;
    self->mark.blend = 7;
    self->mark.texture = dot;
#ifdef VERSION_SCPS_15096
    shade = &self->shade;
#endif
    MGSRadarQuad_setRect(&self->dial, (self->x - self->radius) << 4, (self->y - self->radius) << 4, 8, 8,
                  (self->x + self->radius) << 4, (self->y + self->radius) << 4, 0x7F8, 0x7F8, 0x34808080);
    mark = &self->mark;
#ifdef VERSION_SCPS_15096
    MGSRadarQuad_setRect(shade, 0, 0, 0, 0, 0x1000, 0xE00, 8, 8, 0x34808080);
#else
    MGSRadarQuad_setRect(&self->shade, 0, 0, 0, 0, 0x1000, 0xE00, 8, 8, 0x34808080);
    if (game_tvSystem == 1) {
        /* The other display mode: scale the heights to the screen. */
        /* matching device: y as a local here and below, so both loads have the same form. */
        u16 y = self->y;
        s32 height = self->radius * (f32)pictureHeight * 0.0022321427f;
        MGSRadarQuad_setRect(&self->dial, (self->x - self->radius) << 4, (y - height) << 4, 8, 8,
                      (self->x + self->radius) << 4, (y + height) << 4, 0x7F8, 0x7F8, 0x34808080);
        MGSRadarQuad_setRect(&self->shade, 0, 0, 0, 0, 0x1000, (s32)(pictureHeight * 0.49999997f) << 4, 8, 8, 0x34808080);
    }
#endif
    {
        u16 x = self->x, y = self->y;
        MGSRadarQuad_setRect(mark, (x - 6) << 4, (y - 6) << 4, 8, 8,
                      (x + 6) << 4, (y + 6) << 4, 0x1F0, 0x1F0, 0x8080502D);
    }
    spriteLayers_delete(20);
}
