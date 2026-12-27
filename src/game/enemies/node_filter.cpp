/*
 * NodeFilter: draws only some nodes of a model.
 */
#include "game/enemies/node_filter.h"
#include "game/enemies/matrix_functions.h"

extern "C" {
s32 Puppet_getNodeCount(Puppet *puppet);              /* how many nodes its model has */
EnemyMatrix *Puppet_getNodeMatrices(Puppet *puppet);     /* their matrices in the space of the model */

void NodeFilter_initialize(NodeFilter *self, Puppet *puppet, s32 *nodes, s32 count)
{
    self->puppet = puppet;
    self->showsAll = true;
    self->nodes = nodes;
    self->count = count;

    s32 nodeCount = Puppet_getNodeCount(puppet);
    s8 *stays = new s8[nodeCount];
    for (s32 i = 0; i < nodeCount; i++)
        stays[i] = false;
    for (s32 i = 0; i < count; i++) {
        s32 node = nodes[i];
        if (node >= 0)
            stays[node] = true;
    }

    s32 used = 0;
    for (s32 node = 0; node < nodeCount; node++) {
        if (stays[node])
            nodes[used++] = node;
    }
    self->count = used;
    delete[] stays;
}

void NodeFilter_apply(NodeFilter *self)
{
    if (self->showsAll == 1 || self->puppet == 0)
        return;
    s32 nodeCount = Puppet_getNodeCount(self->puppet);
    EnemyMatrix *matrix = Puppet_getNodeMatrices(self->puppet);
    s128 zero = makeColor(0.0f, 0.0f, 0.0f, 0.0f);
    s32 next = 0;                               /* the next node of the list */
    for (s32 node = 0; node < nodeCount; node++, matrix++) {
        if (node == self->nodes[next]) {
            if (next < self->count - 1)
                next++;
        } else {
            matrix->row[0] = zero;
            matrix->row[1] = zero;
            matrix->row[2] = zero;
        }
    }
}
}
