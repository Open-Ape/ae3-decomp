// Constructor of the options menu: loads its eight page models, three "pm_op_pos_*" and three "pm_bright_*"
// models, looks up their parts and calls func_002A2FD8. Retail keeps both constructor copies: the base-object one
// (C2) at 0x002A1BA0 and the complete-object one (C1) at 0x002A2438, each with its own float literals.
// Needed for the match: Model has no constructor (new Model, then an inline Clear(): a constructor adds a
// conditional cleanup jump per new-expression, which changes where common subexpression elimination stops sharing
// the address registers); the frame counters are floats (their zero stores stay behind the float load).
#include "common.h"

struct Header {
    u8 pad0[8];
    f32 f8;
};
struct Model {
    Header *f0;
    s32 f4, f8, fC, f10, f14, f18;
    void Clear()
    {
        f0 = 0;
        f8 = 0;
        f4 = 0;
        fC = 0;
        f10 = 0;
        f14 = 0;
    }
};
struct Loader {
    u8 pad;
};

extern "C" {
extern Loader *D_006A3320;
extern const char *D_00692618[8];
extern s32 D_00692638[8];
s32 func_0038FCC4(Loader *, const char *, const char *, const char *);
void func_0038D2DC(Model *, s32);
void func_0038D610(Model *, s32);
void func_0038DA5C(Model *, s32);
void func_0038E0F4(Model *, s32);
void func_0038E364(Model *, s32);
void func_0038D280(Model *);
s32 func_0038E4BC(Model *, const char *);
void func_0038DEB0(Model *, s32, s32, f32, f32, f32);
}

static inline Loader *GetLoader()
{
    if (!D_006A3320) {
        D_006A3320 = new Loader;
    }
    return D_006A3320;
}

/* The item that is selected when the menu is opened for the first time. */
#ifdef VERSION_SCPS_15096
enum { FIRST_ITEM = 0 };
#else
enum { FIRST_ITEM = 1 };
#endif

struct B_002A1BA0 {
    s32 f0;
    s32 f4;
    Model *page[8];
    f32 pageEnd[8];
    f32 pageFrame[8];
    s32 f68[4];
    f32 f78;
    u8 pad7C[4];
    f32 f80;
    u8 pad84[4];
    s32 f88, f8C;
    s32 f90[7];
    u8 padAC[0x30];
    s32 fDC[6];
    u8 padF4[0x64];
    s32 f158[6];
    u8 pad170[0x1C];
    s32 item;
    u8 pad190[0x10];
    Model *pos[3];
    f32 posEnd[3];
    f32 posFrame[3];
    Model *bright[3];
    f32 brightEnd[3];
    f32 brightFrame[3];
    B_002A1BA0();
    void Init() __asm__("func_002A2FD8");
};

B_002A1BA0::B_002A1BA0()
{
    s32 i;

    f4 = 0;
    for (i = 0; i < 8; i++) {
        Model *m = new Model;

        m->Clear();
        page[i] = m;
        func_0038D2DC(m, func_0038FCC4(GetLoader(), D_00692618[i], "/static", "ui_static"));
        func_0038D610(m, 6);
        func_0038DA5C(page[i], 0xC);
        func_0038E0F4(page[i], 5);
        func_0038E364(page[i], D_00692638[i]);
        func_0038D280(page[i]);
        pageEnd[i] = page[i]->f0->f8 - 1.0f;
        pageFrame[i] = 0.0f;
    }
    f68[0] = func_0038E4BC(page[2], "s_r1guide");
    f68[1] = func_0038E4BC(page[2], "s_r1");
    f68[2] = func_0038E4BC(page[2], "s_l1guide");
    f68[3] = func_0038E4BC(page[2], "s_l1");
    f78 = 1.0f;
    f80 = 1.0f;
    f88 = 0;
    f8C = 0;
    f90[0] = func_0038E4BC(page[5], "furigana");
    f90[1] = func_0038E4BC(page[5], "jimaku");
    f90[2] = func_0038E4BC(page[5], "shindou");
    f90[3] = func_0038E4BC(page[5], "quickHenshin");
    f90[4] = func_0038E4BC(page[5], "quickMechaSelect");
    f90[5] = func_0038E4BC(page[3], "resetName");
    f90[6] = func_0038E4BC(page[3], "retName");
    fDC[0] = func_0038E4BC(page[6], "sound");
    fDC[1] = func_0038E4BC(page[6], "bgmname");
    fDC[2] = func_0038E4BC(page[6], "sename");
    fDC[3] = func_0038E4BC(page[6], "listening");
    fDC[4] = func_0038E4BC(page[3], "resetName");
    fDC[5] = func_0038E4BC(page[3], "retName");
    f158[0] = func_0038E4BC(page[7], "cameramove");
    f158[1] = func_0038E4BC(page[7], "camerasize");
    f158[2] = func_0038E4BC(page[7], "camerapos");
    f158[3] = func_0038E4BC(page[7], "brightness");
    f158[4] = func_0038E4BC(page[3], "resetName");
    f158[5] = func_0038E4BC(page[3], "retName");
#define LOAD(arr, n, name)                         \
    {                                              \
        Model *m = new Model;                      \
        m->Clear();                                \
        arr[n] = m;                                \
        func_0038D2DC(m, func_0038FCC4(GetLoader(), name, "/static", "ui_static")); \
        func_0038D610(m, 6);                       \
        func_0038DA5C(arr[n], 0xC);                \
        func_0038E0F4(arr[n], 5);                  \
        func_0038D280(arr[n]);                     \
        arr##End[n] = arr[n]->f0->f8 - 1.0f;       \
        arr##Frame[n] = 0.0f;                      \
    }
    LOAD(pos, 2, "pm_op_pos_line");
    LOAD(pos, 0, "pm_op_pos_arrow");
    LOAD(pos, 1, "pm_op_pos_help");
    LOAD(bright, 0, "pm_bright_saru");
    func_0038DEB0(bright[0], func_0038E4BC(bright[0], "saru0"), 1, 10.0f / 255.0f, 10.0f / 255.0f, 10.0f / 255.0f);
    func_0038DEB0(bright[0], func_0038E4BC(bright[0], "saru1"), 1, 20.0f / 255.0f, 20.0f / 255.0f, 20.0f / 255.0f);
    func_0038DEB0(bright[0], func_0038E4BC(bright[0], "saru2"), 1, 40.0f / 255.0f, 40.0f / 255.0f, 40.0f / 255.0f);
    func_0038DEB0(bright[0], func_0038E4BC(bright[0], "saru3"), 1, 50.0f / 255.0f, 50.0f / 255.0f, 50.0f / 255.0f);
    func_0038DEB0(bright[0], func_0038E4BC(bright[0], "saru4"), 1, 60.0f / 255.0f, 60.0f / 255.0f, 60.0f / 255.0f);
    func_0038DEB0(bright[0], func_0038E4BC(bright[0], "saru5"), 1, 70.0f / 255.0f, 70.0f / 255.0f, 70.0f / 255.0f);
    func_0038DEB0(bright[0], func_0038E4BC(bright[0], "saru6"), 1, 80.0f / 255.0f, 80.0f / 255.0f, 80.0f / 255.0f);
    LOAD(bright, 1, "pm_bright_help");
    LOAD(bright, 2, "pm_bright_window");
    item = FIRST_ITEM;
    f0 = 0;
    Init();
}
