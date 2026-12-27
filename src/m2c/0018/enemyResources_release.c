#include "common.h"

typedef struct { s32 n; s32 h4; void *h8; void *hC; } G;
extern G D_0063DD10;
void _ZdaPv(void *);

void enemyResources_release(void) {
    if (D_0063DD10.n > 0) {
        if (--D_0063DD10.n == 0) {
            if (D_0063DD10.hC != NULL) {
                _ZdaPv(D_0063DD10.hC);
            }
            if (D_0063DD10.h8 != NULL) {
                _ZdaPv(D_0063DD10.h8);
            }
        }
    }
}
