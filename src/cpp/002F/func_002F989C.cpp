#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}
// (x, y, 1, 1). The parameters are const, so the compiler uses the literal arguments where the body uses them: the
// (1, 1) half is built first, as in retail.
static inline v4si Vec2(const f32 x, const f32 y)
{
    v4si xy, zw;
    __asm__("ppacw %0,%2,%1" : "=r"(zw) : "r"(1.0f), "r"(1.0f));
    __asm__("ppacw %0,%2,%1" : "=r"(xy) : "r"(x), "r"(y));
    return __builtin_mips5900_ppacw(zw, xy);
}
struct Step;
struct Name {
    s128 a, b;
};
struct Pad {
    u8 pad[0x10];
};
struct Menu {
    u8 pad[0x8C];
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    s32 f2D0;
    s32 f2D4;
};
struct Obj {
    u8 pad0[0x238];
    Menu f238;
    u8 pad2D8[0x4BC - 0x2D8];
    f32 f4BC;
    u8 pad4C0[0x5BC - 0x4C0];
    f32 f5BC;
    u8 pad5C0[0x740 - 0x5C0];
    v4si f740;
    v4si f750;
    s32 f760;
    s32 f764;
    void Camera(Step *) __asm__("func_002F9F7C");
};
typedef void (Obj::*Handler)(Step *);
extern "C" {
extern Pad D_00699D38[];
u32 func_0025B1E0(Step *);
void func_0025B2E0(Step *);
void func_0025B844(Obj *);
void *func_00555134(void *, const char *, Handler, s32);
bool func_00288498(s32, s32, s32);
s32 func_002885D8(s32, const char *);
void func_00288530(s32);
void func_0028E758(Menu *, s32, s32, const char *, const char *, const char *);
void func_0028E96C(Menu *, s32, s32, const char *);
void func_0028EA44(Menu *);
void func_0028ED00(Menu *);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_001F0268(void *);
Name func_0035AB88(const char *) throw();
s32 func_00362178(const Name &);
s32 func_001E8BE8(const char *, const char *, const Name &);
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, v4si);
#else
void func_001E7510(void *, v4si);
#endif
void func_001E7708(void *, v4si);
u8 func_001E7470(void *);
void func_001E744C(void *, s32);
void func_001E7484(void *, s32);
void func_001E7490(void *, s32);
void func_0025B284(Step *, s32);
void func_0025B208(Step *, s32, s32);
void func_0025B2AC(Step *);
void *func_0038AA78(Pad *, s32);
void func_0026CD6C(f32);
void func_0026CCF0(f32);
s32 func_0026CC60(void);
void func_002F989C(Obj *self, Step *step);
}

// One page of the manual: drop the old monitor, create the one for page f764 and place it.
static inline void Show(Obj *self, const char **inst)
{
    if ((u8)func_0037052C(self->f760)) {
        func_001F0268(func_003704E8(self->f760));
    }
    self->f760 = func_001E8BE8("monitor", inst[self->f764], func_0035AB88("minigame_manual"));
#ifdef VERSION_SCPS_15096
    /* matching device: retain the packed coordinates in s0 across the monitor lookup. */
    register v4si pos asm("s0") = Vec2(49.0f, 88.0f);
    asm("" : "+r"(pos));
    func_001E7614(func_003704E8(self->f760), pos);
#else
    func_001E7510(func_003704E8(self->f760), Vec2(0.095703125f, 0.19642855f));
#endif
    func_001E7708(func_003704E8(self->f760), Vec2(0.73f, 0.82f));
    func_001E7470(func_003704E8(self->f760));
    func_001E744C(func_003704E8(self->f760), 1);
    func_001E7484(func_003704E8(self->f760), 1);
    func_001E7490(func_003704E8(self->f760), 0);
}

void func_002F989C(Obj *self, Step *step)
{
    const char *inst[8] = { "apefist_inst1", "apefist_inst2", "apefist_inst3", "apefist_inst4",
                            "apefist_inst5", "apefist_inst6", "apefist_inst7", "apefist_inst8" };

    switch (func_0025B1E0(step)) {
    case 0:
        self->f740 = Vec4(-99.48198f, 14.0f, -20.150753f, 0.0f);
        self->f750 = Vec4(-22.846893f, 38.850964f, -20.57368f, 0.0f);
        func_00555134(self, "Camera", &Obj::Camera, 0x10);
        func_00288498(3, 0x40, 8);
        func_002885D8(3, "text_base");
        func_0028E758(&self->f238, 0, 3, "/minigame/apefist/static", "ui", "ui_botan02");
        self->f4BC = self->f5BC;
        func_0028E758(&self->f238, 1, 3, "/minigame/apefist/static", "ui", "textbox_l");
        func_0028E758(&self->f238, 2, 3, "/minigame/apefist/static", "ui", "af_arrow");
        self->f238.f2C4 = 2;
        func_0028E96C(&self->f238, 3, 2, "arrowLeft2");
        self->f238.f2C8 = 4;
        func_0028E96C(&self->f238, 4, 2, "arrowLeft3");
        self->f238.f2CC = 4;
        func_0028E96C(&self->f238, 5, 2, "arrowRight2");
        self->f238.f2D0 = 3;
        func_0028E96C(&self->f238, 6, 2, "arrowRight3");
        self->f238.f2D4 = 3;
        self->f764 = 0;
        Show(self, inst);
        func_0025B284(step, 2);
        func_0025B208(step, 3, 0);
        break;
    case 1:
        Show(self, inst);
        func_0025B2AC(step);
        break;
    case 2: {
        s32 i;

        for (i = 0; i < 2; i++) {
            Pad *p = &D_00699D38[i];

            if ((s32)func_0038AA78(p, 1) == 3 || (s32)func_0038AA78(p, 1) == 7) {
                if (self->f764 > 0) {
                    func_00362178(func_0035AB88("COM3_NSYS_OK"));
                    self->f764--;
                    if (self->f764 == 0) {
                        self->f238.f2C8 = 4;
                        self->f238.f2CC = 4;
                    } else {
                        self->f238.f2C8 = 3;
                        self->f238.f2CC = 3;
                        self->f238.f2D0 = 3;
                        self->f238.f2D4 = 3;
                    }
                    func_0025B284(step, 1);
                }
                break;
            } else if ((s32)func_0038AA78(p, 1) == 4 || (s32)func_0038AA78(p, 1) == 8 ||
                       (s32)func_0038AA78(p, 0) == 5) {
                if (self->f764 < 7) {
                    func_00362178(func_0035AB88("COM3_NSYS_OK"));
                    self->f764++;
                    func_0025B284(step, 1);
                    if (self->f764 == 7) {
                        self->f238.f2D0 = 4;
                        self->f238.f2D4 = 4;
                    } else {
                        self->f238.f2C8 = 3;
                        self->f238.f2CC = 3;
                        self->f238.f2D0 = 3;
                        self->f238.f2D4 = 3;
                    }
                }
                break;
            } else if ((s32)func_0038AA78(p, 0) == 6) {
                func_00362178(func_0035AB88("COM3_NSYS_Cansel"));
                func_0025B284(step, 6);
                func_0025B208(step, 4, 0);
                break;
            }
        }
        break;
    }
    case 3:
        func_0026CD6C(0.25f);
        func_0025B284(step, 5);
        break;
    case 4:
        func_0026CCF0(0.25f);
        func_0025B284(step, 5);
        break;
    case 5:
        if (!func_0026CC60()) {
            func_0025B2E0(step);
        }
        break;
    case 6:
        if ((u8)func_0037052C(self->f760)) {
            func_001F0268(func_003704E8(self->f760));
        }
        func_0028EA44(&self->f238);
        func_00288530(3);
        func_0025B844(self);
        break;
    }
    func_0028ED00(&self->f238);
}
