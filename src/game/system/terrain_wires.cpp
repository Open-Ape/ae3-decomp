/*
 * Draws the collision triangles of models as lines, a help for the developers (see the header). MeshPrim_drawTriangles calls it for
 * each model in the list of the collision detector's debug display.
 */
#include "game/system/terrain_wires.h"

extern "C" {

extern s32 terrainWires_flag;               /* number of the bit to mark */
extern s32 terrainWires_attribute;          /* the attribute to mark */
extern u8 terrainWires_marksAttribute;      /* which of the two counts */

/* Functions of the graphics library. A packet is a list of commands for the graphics chip; each function writes behind its
 * end and returns the new end. */
s32 GsState_construct(void *settings);
void *RenderContext_getState(void *view, void *settings);
s32 RenderContext_useState(void *view, void *layer);
u64 *RenderContext_beginPacket(void *view, f32 depth);              /* begins a packet */
void RenderContext_endPacket(void *view, u64 *packet);            /* ends it */
u64 *dmaPacket_addGsRegister(u64 *packet, u64 address, u64 value); /* sets a register of the chip */
/* Lines from point to point. */
u64 *dmaPacket_addPlainLineStrip(u64 *packet, void *view, TerrainMatrix *world, s32 count, f32 *color, f32 (*points)[4], u8 *skip);
void I3dMatrix_multiply(TerrainMatrix *out, TerrainMatrix *a, TerrainMatrix *b); /* product of two matrices */

enum { GS_ALPHA_1 = 0x42 };                 /* the register for blending with the picture */

void terrainWires_markFlag(s32 bit)
{
    terrainWires_flag = bit;
    terrainWires_marksAttribute = false;
}

void terrainWires_markAttribute(s32 attribute)
{
    terrainWires_attribute = attribute;
    terrainWires_marksAttribute = true;
}

/* Draws the three edges of a triangle. */
u64 *terrainWires_drawTriangle(u64 *packet, void *view, u16 *triangle, TerrainVertex *vertices, TerrainMatrix *world)
{
    f32 points[4][4];
    f32 color[4];

    u32 properties = vertices[triangle[0]].properties;
    u32 passFlags = properties & 0xFF;
    s32 attribute = (properties >> 8) & 0xFFFF;
    if (terrainWires_marksAttribute == 0 ? (passFlags & (1 << terrainWires_flag)) != 0 : attribute == terrainWires_attribute) {
        color[1] = 0.0f;
        color[2] = 0.0f;
        color[0] = 1.0f;
        color[3] = 1.0f;
    } else {
        color[0] = color[1] = color[2] = color[3] = 1.0f;
    }
    /* The fourth point is the first one again. */
    for (s32 i = 0; i < 4; i++) {
        points[i][3] = 1.0f;
        points[i][0] = vertices[triangle[i % 3]].x;
        points[i][1] = vertices[triangle[i % 3]].y;
        points[i][2] = vertices[triangle[i % 3]].z;
    }
    return dmaPacket_addPlainLineStrip(packet, view, world, 4, color, points, 0);
}

/* Draws all triangles below a node of the tree. */
u64 *terrainWires_drawNode(u64 *packet, void *view, TerrainNode *node, TerrainVertex *vertices, TerrainMatrix *world)
{
    s32 count = node->count;
    s32 i;

    if (count & TERRAIN_NODE_LEAF) {
        u16 (*triangles)[4] = node->triangles;
        count &= 0x7FFF;
        for (i = 0; i < count; i++)
            packet = terrainWires_drawTriangle(packet, view, triangles[i], vertices, world);
    } else {
        TerrainNode *children = node->children;
        for (i = 0; i < count; i++)
            packet = terrainWires_drawNode(packet, view, &children[i], vertices, world);
    }
    return packet;
}

void terrainWires_draw(TerrainModel *model, void *view, TerrainMatrix *world, s32 kind)
{
    TerrainMatrix place;    /* without bones it stays as it is, without a value */
    u8 settings[0x20];
    s32 moves = 1;
    TerrainParts *parts = model->parts;
    s32 count = parts->count;

    GsState_construct(settings);
    RenderContext_useState(view, RenderContext_getState(view, settings));
    u64 *packet = dmaPacket_addGsRegister(RenderContext_beginPacket(view, 0.0f), GS_ALPHA_1, 0);
    if (model->boneOfPart == 0 || model->bones == 0)
        moves = 0;
    for (s32 i = 0; i < count; i++) {
        if (parts->parts[i].enabled == 0)
            continue;
        s32 shapeCount = parts->parts[i].shapeCount;
        if (moves) {
            u16 bone = model->boneOfPart[i];
            if (bone == 0xFFFF)
                continue;
            I3dMatrix_multiply(&place, world, &model->bones[bone]);
        }
        for (s32 j = 0; j < shapeCount; j++) {
            TerrainShape *shape = &parts->parts[i].shapes[j];
            if (shape->kind == kind)
                packet = terrainWires_drawNode(packet, view, shape->root, shape->vertices, &place);
        }
    }
    RenderContext_endPacket(view, packet);
}

}
