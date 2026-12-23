typedef unsigned int u32;
typedef unsigned long long u64;

u64 __udivdi3(u64 a, u64 b);

u64 TimerUSec2BusClock(u32 sec, u32 usec)
{
    return (u64)sec * 147456000 + (u64)usec * 147456000 / 1000000;
}
