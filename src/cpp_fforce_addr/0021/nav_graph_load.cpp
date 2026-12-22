// Builds the run-time navigation graph from a loaded data block: every node gets its corner points, its routes to
// the neighbouring nodes and links to its records in the block.
/* matching device: -fforce-addr keeps the address of each table entry in a register. */
#include "m2c_ee_packed.h"

/* Layouts and names are inferred from their uses. */
struct Point { f32 x, y, z, w; };
struct Area { u8 pad[0x20]; };
struct Link { u8 pad[0x20]; };
struct NodeData {
    u16 area;
    u16 linkCount;
    u8 pad4[6];
    u16 linkKind[3];
    u16 linkIndex[3];
    u16 cornerCount;
    u16 corners[3];
};

struct RouteData {
    u16 count;
    u16 points[1];
};

struct NavFile {
    u8 pad0[0x24];
    s32 nodeCount;
    u8 pad28[0x10];
    s32 table38, nodes, points, links, areas, routes;
};

struct NavTables {
    const NavFile *file;
    const NavFile *base;
    const void *table38;
    const NodeData *nodes;
    const Point *points;
    const Link *links;
    const Area *areas;
    const u16 *routes;

    NavTables(const NavFile *f)
        : file(f), base(f), table38((const u8 *)f + f->table38), nodes((const NodeData *)((const u8 *)f + f->nodes)),
          points((const Point *)((const u8 *)f + f->points)), links((const Link *)((const u8 *)f + f->links)),
          areas((const Area *)((const u8 *)f + f->areas)), routes((const u16 *)((const u8 *)f + f->routes)) {}
};

struct Route {
    s32 count;
    s128 *points;
};

struct NavGraph;
struct NavNode {
    NavGraph *graph;
    Route *routes[3];
    const Link *links[3];
    const Area *area;
    u8 pad20[0x10];
    const NodeData *data;
    u8 pad34[0xC];
    s128 corners[3];
};

extern "C" {
void *func_0036EDAC(s32, const char *, const char *);
void func_0021B254(NavNode *, NavGraph *);
void func_0021B0B0(Route *, s32) throw();
void func_0021B240(Route *, s32, s128);
}
void *operator new(unsigned int);

struct NavGraph {
    NavTables *tables;
    NavNode *nodes;
    u8 pad8[0xC];
    s32 activeCount;
    NavNode *activeNodes;
    u8 pad1C[4];
    s32 nodeCount;

    void load(const void *data);
};

void NavGraph::load(const void *data)
{
    const NavFile *file = (const NavFile *)data;
    if (!file)
        return;
    tables = new NavTables(file);
    nodes = (NavNode *)func_0036EDAC(file->nodeCount * sizeof(NavNode), "NavGraph::naviList",
                                     "void NavGraph::load(const void*)");
    for (s32 i = 0; i < file->nodeCount; i++)
        func_0021B254(&nodes[i], this);
    s32 count = file->nodeCount;
    activeCount = count;
    nodeCount = count;
    activeNodes = nodes;
    for (s32 i = 0; i < file->nodeCount; i++) {
        const NodeData *node = &tables->nodes[i];
        nodes[i].data = node;
        for (s32 j = 0; j < node->cornerCount; j++) {
            const Point *point = &tables->points[node->corners[j]];
            /* matching device: pointer arithmetic lets the compiler step one address over all corners. */
            *((nodes + i)->corners + j) = m2c_ee_vec4_bits(point->x, point->y, point->z, 1.0f);
        }
        if (node->area != 0xFFFF)
            nodes[i].area = &tables->areas[node->area];
        else
            nodes[i].area = 0;
        for (s32 j = 0; j < node->linkCount; j++) {
            switch (node->linkKind[j]) {
            case 0:
                break;
            case 1: {
                const RouteData *list = (const RouteData *)&tables->routes[node->linkIndex[j]];
                Route *route = (Route *)operator new(sizeof(Route));
                func_0021B0B0(route, list->count);
                nodes[i].routes[j] = route;
                for (s32 k = 0; k < list->count; k++) {
                    const Point *point = &tables->points[list->points[k]];
                    func_0021B240(route, k, m2c_ee_vec4_bits(point->x, point->y, point->z, 0.0f));
                }
                break;
            }
            case 2:
                nodes[i].links[j] = &tables->links[node->linkIndex[j]];
                break;
            }
        }
    }
}
