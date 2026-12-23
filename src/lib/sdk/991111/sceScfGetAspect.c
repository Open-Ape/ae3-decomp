#include "common.h"

int IsT10K(void);
void GetOsdConfigParam(u32 *value);
extern u8 devAspect __asm__("D_0069A4CA");

int sceScfGetAspect(void)
{
    u32 config;
    if (IsT10K())
        return devAspect;
    GetOsdConfigParam(&config);
    return (config >> 1) & 3;
}
