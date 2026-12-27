#include "common.h"
#include "m2c_macros.h"

M2C_UNK deque_popBackAux_PlatformMatrix();

typedef struct { u8 b[64]; } E69A0;
typedef struct { u8 pad[0x18]; E69A0 *cur; E69A0 *first; } S69A0;
static inline void destroy69A0(E69A0 *p) { (void)p; }
/* Drops the oldest matrix from the list of last matrices of a platform. */
void deque_popBack_PlatformMatrix(S69A0 *arg0) {
    if (arg0->cur != arg0->first) {
        arg0->cur = arg0->cur - 1;
        destroy69A0(arg0->cur);
    } else {
        deque_popBackAux_PlatformMatrix(arg0);
    }
}
