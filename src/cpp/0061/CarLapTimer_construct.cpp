#include "common.h"

extern "C" void CarLapTimer_constructCorners(void *);

struct Base {
    Base() { CarLapTimer_constructCorners(this); }
    u8 pad[0x40];
};
struct E {
    int v;
    E() : v(0) {}
};
struct CarLapTimer : Base {
    int arr[3];
    f32 f4C;
    f32 f50;
    int f54;
    u8 b58;
    u8 pad59[0xF];
    int f68;
    CarLapTimer();
};

CarLapTimer::CarLapTimer()
{
    int *q = arr;
    for (int i = 2; i >= 0; i--)
        *q++ = 0;
    f4C = 0;
    f50 = f4C;
    f54 = 0;
    b58 = 0;
    f68 = 0;
}
