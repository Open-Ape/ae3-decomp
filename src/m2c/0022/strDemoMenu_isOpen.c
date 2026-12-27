#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern u8 D_00647C90;

/* Tells whether the debug menu with the real-time demos of the stage is open; nothing calls it. */
u8 strDemoMenu_isOpen(void) {
    return D_00647C90;
}
