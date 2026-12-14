#include "common.h"

struct Model {
    f32 *header;
    s32 f4, f8, fC, f10, f14, f18;

    Model()
    {
        header = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};

struct Loader { u8 pad; };

extern "C" {
extern Loader *D_006A3320;
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038D280(Model *);
s32 func_0038E4BC(Model *, const char *);
s32 func_00236878();
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = new Loader;
    return D_006A3320;
}

struct B_002B3434 {
    u8 enabled;
    Model *start, *time;
    float frame, end, initial;
    float count;
#ifdef VERSION_SCES_53642
    float extra;  /* PAL only */
#endif
    int ids[5];
    B_002B3434();
};

B_002B3434::B_002B3434()
{
    int on = func_00236878();
    enabled = on;
    if (!on)
        return;

    Model *m = new Model;
    start = m;
    func_0038D2DC(m, func_0038FCC4(GetLoader(), "ui_time_start", "/static", "ui_static"));
    func_0038D610(m, 7);
    func_0038DA5C(start, 12);
#ifdef VERSION_SCES_53642
    frame = start->header[2] - 1.0f;
    extra = 0;
    initial = frame;
#else
    initial = frame = start->header[2] - 1.0f;
#endif

    Model *n = new Model;
    time = n;
    func_0038D2DC(n, func_0038FCC4(GetLoader(), "info_time", "/static", "ui_static"));
    func_0038D610(n, 7);
    func_0038DA5C(time, 12);
    func_0038D280(time);
    end = time->header[2] - 1.0f;
    count = 0;
    ids[0] = func_0038E4BC(time, "cupnum4");
    ids[1] = func_0038E4BC(time, "cupnum3");
    ids[2] = func_0038E4BC(time, "cupnum2");
    ids[3] = func_0038E4BC(time, "cupnum1");
    ids[4] = func_0038E4BC(time, "cupnum0");
}
