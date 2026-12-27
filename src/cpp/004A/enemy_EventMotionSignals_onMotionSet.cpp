// Halves a counter until it is zero: a delay loop. Only a data table refers to it.
extern "C" void enemy_EventMotionSignals_onMotionSet(void *, void *, int n)
{
    while (n)
        n >>= 1;
}
