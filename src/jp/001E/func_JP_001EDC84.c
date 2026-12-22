/* Prints a UTF-8 string with the debug font, which takes EUC-JP. */
#ifdef VERSION_SCPS_15096
#include "common.h"

typedef struct {
    u8 b;
} Dbg;

extern u16 D_JP_00716548[];
extern u8 D_0073A1F0[];
extern u8 D_006DC520[];

u32 strlen(const char *text);
void func_001F12B0(const char *src, s32 size, u16 *dst, s32 capacity);
void func_JP_001ED94C(const u16 *src, u8 *dst);
Dbg *func_0015DA88(void);
void func_0015DAD0(Dbg *, s32);
void func_0015DAE0(Dbg *, s32);
void func_0015DAE8(Dbg *, const char *, ...);

void func_JP_001EDC84(const char *text) {
    Dbg d;

    func_001F12B0(text, strlen(text), D_JP_00716548, 0x800);
    func_JP_001ED94C(D_JP_00716548, D_0073A1F0);
    d = *func_0015DA88();
    func_0015DAE0(&d, -14);
    func_0015DAD0(&d, 0x80000000);
    func_0015DAE8(&d, (const char *)D_006DC520, D_0073A1F0);
}
#endif
