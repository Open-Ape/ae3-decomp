// Halves a counter until it is zero: a delay loop. Only a data table refers to it.
extern "C" void func_004A15B4(void *, void *, int n)
{
    while (n)
        n >>= 1;
}
