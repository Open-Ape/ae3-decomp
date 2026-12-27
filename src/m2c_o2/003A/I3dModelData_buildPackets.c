#include "common.h"

typedef struct Node {
    void *data;
    u32 info;
    struct Node *children;
    void *parent;
} Node;

char *I3dRoot_getPacketBuffer(char *);
s32 I3dShape_getSkinnedGeometry(char *);
s32 I3dShape_hasSkinnedGeometry(char *);
char *I3dShape_getRigidGeometry(char *);
s32 I3dShape_hasRigidGeometry(char *);
s32 I3dMeshGroup_buildChains(Node *, s32);

/* Builds the DMA chains of all meshes of a model in the space reserved in its file; called when a model has been loaded. */
s32 I3dModelData_buildPackets(char *object)
{
    Node *root = (Node *)(object + 0x10);
    s32 current = **(s32 **)I3dRoot_getPacketBuffer((char *)root);
    Node *top = root->children + 2;
    u32 count = top->info << 8 >> 8;
    if (count) {
        Node *p = top->children;
        Node *end = p + count;
        do {
            if (I3dShape_hasSkinnedGeometry((char *)p)) {
                Node *group = ((Node *)I3dShape_getSkinnedGeometry((char *)p))->children;
                Node *it = group->children;
                Node *limit = it + (group->info << 8 >> 8);
                do {
                    Node *parent = it->children;
                    Node *child = parent->children;
                    Node *finish = child + (parent->info << 8 >> 8);
                    do {
                        current = I3dMeshGroup_buildChains(child, current);
                        ++child;
                    } while (child != finish);
                    ++it;
                } while (it != limit);
            }
            if (I3dShape_hasRigidGeometry((char *)p)) {
                Node *group = ((Node *)I3dShape_getRigidGeometry((char *)p))->children + 1;
                Node *it = group->children;
                Node *limit = it + (group->info << 8 >> 8);
                do {
                    Node *parent = it->children;
                    Node *child = parent->children;
                    Node *finish = child + (parent->info << 8 >> 8);
                    do {
                        current = I3dMeshGroup_buildChains(child, current);
                        ++child;
                    } while (child != finish);
                    ++it;
                } while (it != limit);
            }
            ++p;
        } while (p != end);
    }
    return 0;
}
