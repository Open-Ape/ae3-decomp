/* The strings are named rather than written as literals: with them in this object's .rodata, the 0.1f literal is
   followed by section padding, which differs from retail's next literal (0.5f), so the checker cannot place it. */
// I3dManager::initialize(): allocates the I3D render work area and the 3 MB trash buffer, then sets the renderer up.
#include "common.h"

extern "C" {
extern void *D_0064942C;
extern void *D_00649420;
extern s32 D_00635480;
extern const char D_006EB3D0[]; /* "static void I3dManager::initialize()" (__PRETTY_FUNCTION__) */
extern const char D_006EB3F8[]; /* "I3dRender" */
extern const char D_006EB408[]; /* "I3D Trash (0)" */
void func_0025457C(void);
void *func_0036EDAC(s32 size, const char *name, const char *func);
s32 func_003B4178(void *r, void *buf, s32 size, s32 n);
s32 func_003B3658(void *r, s32 w, s32 h);
void func_003B4078(void *r, f32 v);
}

class I3dManager {
public:
    static void initialize();
};

void I3dManager::initialize()
{
    func_0025457C();
    D_0064942C = func_0036EDAC(0x70F0, D_006EB3F8, D_006EB3D0);
    D_00649420 = func_0036EDAC(0x2E0000, D_006EB408, D_006EB3D0);
    func_003B4178(D_0064942C, D_00649420, 0x2E0000, 2);
#ifdef VERSION_SCPS_15096
    func_003B3658(D_0064942C, 0x150, 0xB0);
#else
    if (D_00635480 == 1)
        func_003B3658(D_0064942C, 0x180, 0x80);
    else
        func_003B3658(D_0064942C, 0x150, 0xB0);
#endif
    func_003B4078(D_0064942C, 0.1f);
}
