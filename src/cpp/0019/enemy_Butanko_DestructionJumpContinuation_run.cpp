#include "common.h"

extern "C" void enemy_Butanko_finishDestruction(void*);

/* Finishes destruction when the spinning jump ends. */
extern "C" void enemy_Butanko_DestructionJumpContinuation_run(void* arg0, void* arg1, void* arg2)
{
    enemy_Butanko_finishDestruction((u8*)arg2 + 16);
}
