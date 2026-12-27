#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_00741800[];

/* Sets a piece of music that replaces the usual music of the area, for boss fights; an empty name ends that. */
void mgsStage_setMusic(void *arg0) {
    D_00741800[0] = ((s128 *)arg0)[0];
    D_00741800[1] = ((s128 *)arg0)[1];
}
