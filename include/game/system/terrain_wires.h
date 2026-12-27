#ifndef GAME_SYSTEM_TERRAIN_WIRES_H
#define GAME_SYSTEM_TERRAIN_WIRES_H

#include "common.h"

/*
 * Draws the triangles that things collide with as lines, for the developers. A page of the debug menu ("terrain collision")
 * chooses one property of the triangles: those that have it are red, all others white.
 */

struct TerrainVertex {
    f32 x, y, z;            /* 0x0 */
    u32 properties;         /* 0xC: of the triangle that begins with this vertex: bits 0 to 7 say what passes through it,
                               bits 8 to 23 are the number of its attribute */
};

/* A node of the tree that divides the triangles of a shape by their place. */
struct TerrainNode {
    u16 count;              /* 0x0: number of children; with TERRAIN_NODE_LEAF, of triangles */
    u16 unknown_02;
    s32 unknown_04;
    union {                 /* 0x8 */
        TerrainNode *children;
        u16 (*triangles)[4]; /* three numbers of vertices and one that is not used here */
    };
};

enum { TERRAIN_NODE_LEAF = 0x8000 };

struct TerrainShape {
    u8 unknown_00[0x20];
    s32 kind;               /* 0x20: compared with TerrainModel::kind; probably what it collides with */
    s32 unknown_24;
    TerrainNode *root;      /* 0x28 */
    TerrainVertex *vertices; /* 0x2C */
};

struct TerrainPart {
    s32 unknown_00;
    u16 shapeCount;         /* 0x4 */
    u16 enabled;            /* 0x6: 0: is not drawn */
    TerrainShape *shapes;   /* 0x8 */
};

struct TerrainParts {
    u8 unknown_00[0x14];
    u16 count;              /* 0x14 */
    u16 unknown_16;
    TerrainPart *parts;     /* 0x18 */
};

typedef f32 TerrainMatrix[4][4] __attribute__((aligned(16)));

/* What terrainWires_draw gets. */
struct TerrainModel {
    TerrainParts *parts;    /* 0x00 */
    TerrainMatrix *bones;   /* 0x04: 0: the model does not move */
    u16 *boneOfPart;        /* 0x08: number of the matrix for each part, 0xFFFF: the part is not drawn; may be 0 */
    s32 kind;               /* 0x0C */
    void *unknown_10;       /* always 0 */
    s32 unknown_14;         /* always 0 */
};

extern "C" {

/* Mark the triangles with this bit of the pass flags (0 to 7), or with this attribute. The last call counts. */
void terrainWires_markFlag(s32 bit);
void terrainWires_markAttribute(s32 attribute);

/* Draws all shapes of one kind. `view` belongs to the graphics library, `world` brings the model to its place. */
void terrainWires_draw(TerrainModel *model, void *view, TerrainMatrix *world, s32 kind);

}

#endif
