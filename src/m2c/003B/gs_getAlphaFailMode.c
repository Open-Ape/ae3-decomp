#include "common.h"

/* Turns the number of a model file for what still gets written after a failed alpha test into the value of the GS. */
int gs_getAlphaFailMode(unsigned x)
{
    int y = 0;
    switch (x) {
    case 15:
        y = 2;
        break;
    case 16:
        y = 1;
        break;
    case 24:
        y = 3;
        break;
    }
    return y;
}
