#include "common.h"

/* forwards to AimList_rateInCone; built without sibling calls (jal + epilogue) */
s32 AimList_rateInCone();

/* Tests the entity at its aim point and supplies ratings for the search or for a later check of existing targets. */
s32 AimList_rateEntity(char *p, s32 a1, s32 a2, s32 a3)
{
    return AimList_rateInCone((s32)p, a1, a2, a3, 1);
}
