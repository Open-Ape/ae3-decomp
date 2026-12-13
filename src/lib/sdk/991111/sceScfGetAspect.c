#include "common.h"

int IsT10K(void);
void getConfig(u32 *value) __asm__("func_00435B90");
extern u8 devAspect __asm__("D_0069A4CA");

int sceScfGetAspect(void)
{
    u32 config;
    if (IsT10K())
        return devAspect;
    getConfig(&config);
    return (config >> 1) & 3;
}
