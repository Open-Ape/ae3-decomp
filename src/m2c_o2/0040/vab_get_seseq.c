#include "common.h"

typedef struct {
    s32 f0;
    s32 pad[4];
    u8 *f14;
    s32 rest[5];
} SgVab;

extern SgVab D_0074F840[];
extern char D_00727A60[];
extern char D_00727A70[];
extern char D_0072C5A0[];

s32 vab_isOpen(s32 arg0);
void sg2_debugPrint(char *file, s32 line, char *func, char *fmt);

u8 *vab_get_seseq(s32 vab, s32 seq, s32 se) {
    SgVab *e = &D_0074F840[vab];
    u16 *p;
    u32 idx;

    if (!vab_isOpen(vab)) {
        sg2_debugPrint(D_00727A60, 0xF1, D_00727A70, D_0072C5A0);
        return 0;
    }
    if (e->f14 == 0) {
        sg2_debugPrint(D_00727A60, 0xF7, D_00727A70, D_0072C5A0);
        return 0;
    }
    p = *(u16 **)(e->f14 + 0x3C);
    if (p == 0) {
        sg2_debugPrint(D_00727A60, 0xFE, D_00727A70, D_0072C5A0);
        return 0;
    }
    if (p[0] < seq) {
        sg2_debugPrint(D_00727A60, 0x105, D_00727A70, D_0072C5A0);
        return 0;
    }
    idx = p[seq + 1] >> 1;
    if (p[idx] < se) {
        sg2_debugPrint(D_00727A60, 0x10B, D_00727A70, D_0072C5A0);
        return 0;
    }
    return (u8 *)p + p[idx + se + 1];
}
