#include "common.h"


#ifdef VERSION_SCPS_15096
extern const char D_006DBC20[];
void Octaword_fromText(s128 *, const char *);
void func_001EA018(const s128 *, s32, s32);
#endif
s32 func_001DF8E8(s32);
s32 func_001ED364(void);
s32 func_001E1180(void);
s32 func_001EEE68(void);
s32 func_001E85B4(f32);
void *func_0041B800(s32);
s32 BitmapTagHandler_construct(void *);
s32 StopTagHandler_construct(void *);
s32 func_0035F344(void *);
s32 func_001EE53C(void *);

void func_001E91E0(void)
{
    void *p;
#ifdef VERSION_SCPS_15096
    s128 name[2];
#else
    func_001DF8E8(1);
    func_001ED364();
#endif
    func_001E1180();
    func_001EEE68();
    func_001E85B4(0.75f);
#ifdef VERSION_SCPS_15096
    Octaword_fromText(name, D_006DBC20);
    func_001EA018(name, 0, 0);
#endif
    p = func_0041B800(0x30);
    BitmapTagHandler_construct(p);
    func_001EE53C(p);
    p = func_0041B800(0x30);
    StopTagHandler_construct(p);
    func_001EE53C(p);
    p = func_0041B800(0x60);
    func_0035F344(p);
    func_001EE53C(p);
}
