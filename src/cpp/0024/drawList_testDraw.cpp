#include "common.h"

/* Sets up layer 16: loads its two textures, picks its two draw modes, then
 * draws one large textured panel and a column of five 4-unit squares, each
 * one step further along the diagonal. */

enum { LAYER = 16, WHITE = 0x80808080 };

struct Vertex {
    u32 xy;
    u32 uv;
    u32 color;
};

struct Quad {
    u8 unk0;
    u8 flags;
    s16 texture;
    Vertex vertex[4];
};

extern "C" {
extern const char D_006EB050[];
extern const char D_006EB060[];
extern const char D_006EB070[];
extern const char D_006EB078[];
void drawList_addTextures(s32 layer, s32 *textures, s32 count);
void drawList_addQuad(s32 layer, const Quad *quad);
void drawList_addMoreTextures(s32 layer, s32 *modes, s32 count);
void *getTexDb();
s32 TexDb_findText(void *manager, const char *name);
}

/* Both halves of a packed pair carry four fraction bits. */
static inline u32 Pack(s32 x, s32 y)
{
    return y << 20 | x << 4;
}

static inline s32 FindTexture(const char *name)
{
    return TexDb_findText(getTexDb(), name);
}

static inline void SetVertex(Vertex &vertex, u32 xy, u32 uv)
{
    vertex.xy = xy;
    vertex.uv = uv;
    vertex.color = WHITE;
}

/* Draws a panel and five squares with test pictures, probably to try the lists out; nothing calls it. */
extern "C" void drawList_testDraw()
{
    Quad quad;
    s32 ids[2];

    ids[0] = FindTexture(D_006EB050);
    ids[1] = FindTexture(D_006EB060);
    drawList_addTextures(LAYER, ids, 2);

    ids[0] = 0x801;
    ids[1] = 0x800;
    drawList_addMoreTextures(LAYER, ids, 2);

    quad.texture = FindTexture(D_006EB070);
    quad.flags = 0;
    SetVertex(quad.vertex[0], Pack(0x720, 0x820), Pack(0, 0));
    SetVertex(quad.vertex[1], Pack(0x7A0, 0x820), Pack(0x200, 0));
    SetVertex(quad.vertex[2], Pack(0x720, 0x8A0), Pack(0, 0x1C0));
    SetVertex(quad.vertex[3], Pack(0x7A0, 0x8A0), Pack(0x200, 0x1C0));
    drawList_addQuad(LAYER, &quad);

    for (s32 i = 0; i < 5; i++) {
        quad.texture = FindTexture(D_006EB078);
        quad.flags = 0;
        SetVertex(quad.vertex[0], Pack(0x720 + i * 24, 0x7A0 - i * 24), Pack(0, 0));
        SetVertex(quad.vertex[1], Pack(0x760 + i * 24, 0x7A0 - i * 24), Pack(0x40, 0));
        SetVertex(quad.vertex[2], Pack(0x720 + i * 24, 0x7E0 - i * 24), Pack(0, 0x40));
        SetVertex(quad.vertex[3], Pack(0x760 + i * 24, 0x7E0 - i * 24), Pack(0x40, 0x40));
        drawList_addQuad(LAYER, &quad);
    }
}
