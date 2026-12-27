#include "common.h"

/* Each lookup writes a byte pointer at offset 0x4C. */
typedef struct { u8 pad[0x4C]; u8 *value; } Entry;
extern const char D_0071C6B8[], D_0071C6C0[], D_0071C6C8[], D_0071C6D0[];
/* matching device: independent references keep the three adjacent byte addresses distinct. */
extern u8 D_006999F4, D_006999F5, D_006999F6;
s32 scrollConsoles_find(const char *);
Entry *SHandle_h2p(s32);
void ScrollConsole_print(Entry *, const char *);

/* Ties the scroll consoles lua, trap and sound to the trap switches and prints a warning in lua and trap that some
 * messages only appear with trap debugging on. */
/* matching device: -fno-optimize-sibling-calls retains the final call and return. */
void trapMonitor_connectConsoles(void)
{
    SHandle_h2p(scrollConsoles_find(D_0071C6B8))->value = &D_006999F4;
    SHandle_h2p(scrollConsoles_find(D_0071C6C0))->value = &D_006999F5;
    SHandle_h2p(scrollConsoles_find(D_0071C6C8))->value = &D_006999F6;
    ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_0071C6C0)), D_0071C6D0);
    ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_0071C6B8)), D_0071C6D0);
}
