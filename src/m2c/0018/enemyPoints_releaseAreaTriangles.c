#include "common.h"

typedef struct { u8 pad[0x1024]; void *p; s32 ref; } E;
typedef struct { u8 pad[0x1324]; s32 count; } G;
extern G D_0063DD10;
void _ZdaPv(void *);

void enemyPoints_releaseAreaTriangles(void *ptr) {
    s32 i;
    for (i = 0; i < 64; i++) {
        G *g = &D_0063DD10;
        E *e = (E *)((u8 *)g + i * 12);
        if (e->p == ptr) {
            if (--e->ref == 0) {
                if (ptr != NULL) {
                    _ZdaPv(ptr);
                }
                e->p = NULL;
                g->count--;
            }
            return;
        }
    }
}
