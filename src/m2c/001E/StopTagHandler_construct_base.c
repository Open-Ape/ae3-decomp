#include "common.h"

typedef struct {
    s128 a;
    s128 b;
} Q2;

extern s32 func_001EE308(void *);
extern Q2 Octaword_fromText(void *);
extern s32 func_001EDFFC(void *, void *);
extern u8 BitmapTagHandler_vtable[];
extern u8 D_006DB460[];
extern u8 D_006DB478[];
extern u8 StopTagHandler_vtable[];
extern u8 D_006DC360[];
extern u8 D_006DC370[];



void StopTagHandler_construct_base(u8 *self) {
    Q2 t;

    func_001EE308(self);
    *(void **)self = StopTagHandler_vtable;
    t = Octaword_fromText(D_006DC360);
    *(Q2 *)(self + 0x10) = t;
    func_001EDFFC(self, D_006DC370);
}
