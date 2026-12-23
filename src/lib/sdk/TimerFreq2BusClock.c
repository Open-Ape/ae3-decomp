#include "common.h"

u64 TimerFreq2BusClock(float frequency)
{
    return (u64)(147456000.0f / frequency);
}
