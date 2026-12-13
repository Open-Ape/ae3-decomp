#include "common.h"
extern int ncmdSema __asm__("D_0069A528");
extern u8 ncmdResult[] __asm__("D_0069A580");
extern u8 ncmdBuffer[] __asm__("D_0069A600");
extern u8 ncmdClient[] __asm__("D_0069B6D0");
extern int scmdSema __asm__("D_0069A52C");
extern u8 scmdResult[] __asm__("D_0069B700");
extern u8 scmdBuffer[] __asm__("D_0069BB40");
extern u8 scmdClient[] __asm__("D_0069C080");

/* SDK callers use these selectors to query the two command queues. Unknown
 * selectors publish zero. The return value is the same for every query. */
int _sceCdSC(u32 selector, u32 *value)
{
    u32 selected;
    if (selector == 0x8001) goto get_ncmdSema;
    if (selector == 0x8003) goto get_ncmdResult;
    if (selector == 0x8002) goto get_ncmdBuffer;
    if (selector == 0x8004) goto get_ncmdClient;
    if (selector == 0x8011) goto get_scmdSema;
    if (selector == 0x8013) goto get_scmdResult;
    if (selector == 0x8012) goto get_scmdBuffer;
    selected = selector == 0x8014 ? (u32)scmdClient : 0;
    goto publish;

get_scmdBuffer:
    selected = (u32)scmdBuffer;
    goto publish;
get_scmdResult:
    selected = (u32)scmdResult;
    goto publish;
get_scmdSema:
    selected = (u32)scmdSema;
    __asm__("" : "+r"(selected));
    goto publish;
get_ncmdClient:
    selected = (u32)ncmdClient;
    goto publish;
get_ncmdBuffer:
    selected = (u32)ncmdBuffer;
    goto publish;
get_ncmdResult:
    selected = (u32)ncmdResult;
    goto publish;
get_ncmdSema:
    selected = (u32)ncmdSema;
publish:
    *value = selected;
    return 1;
}
