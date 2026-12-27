#include "quadword_pair.h"

void *configPool_findTable(const void *, s32);
extern const u8 D_006D0850[];
s32 ExdbEnemyImpact_getTypeName(void);
void *ExdbEnemyImpact_findRow(void *, QuadwordPair);

/* Returns the impact settings for the supplied key when an enemy receives a motion event. */
void *enemy_System_findImpact(const QuadwordPair *source) {
    void *table = configPool_findTable(D_006D0850, ExdbEnemyImpact_getTypeName());
    return ExdbEnemyImpact_findRow(table, COPY_QUADWORD_PAIR(*source));
}
