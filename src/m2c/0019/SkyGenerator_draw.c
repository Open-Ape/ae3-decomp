#include "common.h"
#include "game/enemies/SkyGenerator.h"

void Puppet_draw(void *);
void ThrownEnemy_draw(void *);

/* Draws the sky generator's puppet followed by any thrown enemies still in its list. */
int SkyGenerator_draw(SkyGenerator *g)
{
    int i;
    Puppet_draw(g->model);
    for (i = 0; g->linked && i < 16; ++i)
        if (g->slots[i])
            ThrownEnemy_draw(g->slots[i]);
    return 0;
}
