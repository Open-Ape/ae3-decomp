#include "common.h"

/* The EE bus clock runs at 147.456 MHz. */
float TimerBusClock2Freq(u64 ticks)
{
    return 147456000.0f / (float)ticks;
}
