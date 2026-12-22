#include "common.h"
#include "m2c_macros.h"

s32 func_0036EDAC();   /* extern */
void **func_0041B800();                      /* extern */
M2C_UNK sprintf(u8 *, M2C_UNK *, s32);              /* extern */
void func_0026EEF4();                               /* static */
void func_0026EFF4();                               /* static */
extern void *D_00649728;
extern M2C_UNK D_006ED070;
extern M2C_UNK D_006ED0A0;

#ifdef VERSION_SCPS_15096
s32 sceOpen(const char *, s32, ...);
extern const char D_JP_006CA638[];

/* Records are collected in memory and written to the file when it is closed. */
typedef struct {
    u8 records[64][6];
    s32 count;
    s32 file;
} RecordFile;

void func_0026EE54(void *arg0) {
    u8 path[0x80];
    void *d;
    RecordFile *p;

    if (M2C_FIELD(D_00649728, s32 *, 0x3C) != 0) {
        func_0026EFF4();
    }
    if (M2C_FIELD(D_00649728, s32 *, 0x38) != 0) {
        func_0026EEF4();
    }
    d = D_00649728;
    p = func_0041B800(0x188);
    p->count = 0;
    sprintf(path, D_JP_006CA638, arg0);
    p->file = sceOpen(path, 0x602);
    M2C_FIELD(d, RecordFile **, 0x38) = p;
}
#else
void func_0026EE54(void *arg0) {
    void **p;
    void *d;
    s32 t;

    if (M2C_FIELD(D_00649728, s32 *, 0x3C) != 0) {
        func_0026EFF4();
    }
    if (M2C_FIELD(D_00649728, s32 *, 0x38) != 0) {
        func_0026EEF4();
    }
    d = D_00649728;
    p = func_0041B800(0xC);
    p[0] = arg0;
    M2C_FIELD(p, s32 *, 8) = 0;
    t = func_0036EDAC(0xA8C0, &D_006ED0A0, &D_006ED070);
    M2C_FIELD(d, void ***, 0x38) = p;
    M2C_FIELD(p, s32 *, 4) = t;
}
#endif
