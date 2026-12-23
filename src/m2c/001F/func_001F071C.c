#include "gs_color.h"

unsigned long func_003B11D0(int r, int g, int b, int a, float q);

/* The object that func_001F06B4 and func_001F06E0 set up. */
typedef struct {
    s8 unk0;
    Color color;
} Object;

void func_001F071C(Object *p) {
    p->color = func_003B11D0(128, 128, 128, 128, 1.0f);
}
