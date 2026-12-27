#include "common.h"

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u16 loaded;
    u8 pad18[4];
    u8 *elems;
    s32 p20;
    s32 p24;
    s32 p28;
} Obj003A7680;

s32 I3dMotionData_checkMagic(Obj003A7680 *);
s32 i3d_addToAddress(void *, Obj003A7680 *);
s32 I3dMotionData_isVersionSupported(Obj003A7680 *);

/* Makes a loaded motion file usable by turning its offsets into addresses; returns 0 or an error code. */
s32 I3dMotionData_offsetsToPointers(Obj003A7680 *p) {
    s32 r;
    s32 n;
    s32 i;
    s32 off;

    r = I3dMotionData_checkMagic(p);
    if (r != 0) {
        return r;
    }
    if (I3dMotionData_isVersionSupported(p) == 0) {
        return 4;
    }
    if (p->loaded == 0) {
        return 0;
    }
    n = p->count;
    i3d_addToAddress(&p->elems, p);
    i3d_addToAddress(&p->p20, p);
    i3d_addToAddress(&p->p24, p);
    i3d_addToAddress(&p->p28, p);
    if (n != 0) {
        off = 0;
        for (i = n; i != 0; i--) {
            i3d_addToAddress(p->elems + off, p);
            i3d_addToAddress(p->elems + off + 8, p);
            off += 12;
        }
    }
    p->loaded = 0;
    return 0;
}
