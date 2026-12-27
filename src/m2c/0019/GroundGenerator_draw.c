#include "common.h"
#include "game/enemies/GroundGenerator.h"

void Puppet_draw(void *);
void ThrownEnemy_draw(void *);

/* Draws the ground generator's puppet followed by any thrown enemies still in its list. */
int GroundGenerator_draw(GroundGenerator *g)
{
    int i;
    Puppet_draw(g->resource);
    for (i = 0; g->active && i < 16; ++i)
        if (g->children[i])
            ThrownEnemy_draw(g->children[i]);
    return 0;
}
