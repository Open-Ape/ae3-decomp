#include "m2c_ee_packed.h"
extern s128 D_00730800, D_00730810;

/* Sets two static vectors, 18 units up and 100 or 30 units back; probably camera distances, but nothing reads them. */
void monkeyScreen_initStatics(int init, int priority)
{
    if (!((priority ^ 65535) | (init ^ 1))) {
        s128 xy = m2c_ee_ppacw_bits(18.0f, 0.0f);
        s128 first = m2c_ee_ppacw_bits(0.0f, 100.0f);
        s128 second = m2c_ee_ppacw_bits(0.0f, 30.0f);
        D_00730800 = m2c_ee_ppacw(first, xy);
        D_00730810 = m2c_ee_ppacw(second, xy);
    }
}

extern s128 D_007304C0, D_007304D0;

/* Sets the two static vectors between which the camera glides when the screen opens: 18 units up and 135 or 80 units
 * back. */
void cameraScreen_initStatics(int init, int priority)
{
    if (!((priority ^ 65535) | (init ^ 1))) {
        s128 xy = m2c_ee_ppacw_bits(18.0f, 0.0f);
        s128 first = m2c_ee_ppacw_bits(0.0f, 135.0f);
        s128 second = m2c_ee_ppacw_bits(0.0f, 80.0f);
        D_007304C0 = m2c_ee_ppacw(first, xy);
        D_007304D0 = m2c_ee_ppacw(second, xy);
    }
}
