#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void *scrollConsoles_find(const char *);
void *SHandle_h2p(void *);
void ScrollConsole_print(void *, const char *, Name *);
void std_vector_Octaword_pushBack(void *, Name *);

extern const char D_007149D0[];
extern const char D_00714A08[];
extern u8 D_00698110[];

/* Adds a sound that stays silent during a film scene. */
void soundFilter_addDemoMute(Name *name)
{
    Name copy = *name;
    ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_007149D0)), D_00714A08, &copy);
    std_vector_Octaword_pushBack(D_00698110, &copy);
}
