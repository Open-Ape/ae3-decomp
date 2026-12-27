#include "common.h"

typedef struct {
    s32 serial;
    s32 index;
    s32 handle[0x200];
    void *ptr[0x200];
    char name[0x200][8];
} ShTable;

s32 DIntr(void);
s32 EIntr(void);
void Sg2Mem_checkInit(void);
s32 sh_getNullHandle(void);
void scePrintf(const char *, ...);
void sg2_fatalError(const char *, s32, const char *, const char *, ...);
void *Sg2MemAlloc(s32, const char *);
u32 strlen(const char *);
char *strcpy(char *, const char *);
extern ShTable D_0074FDC0;
extern char D_00727AC0[];
extern char D_00727B00[];
extern char D_00727B38[];
extern char D_00727B48[];
extern char D_00727B60[];
extern char D_0072C5B0[];
extern char D_0072C5B8[];

s32 sh_alloc(s32 size, const char *name) {
    s32 old;
    s32 tries;
    s32 h;
    s32 idx;
    s32 serial;

    old = DIntr();
    tries = 0;
    Sg2Mem_checkInit();
    sh_getNullHandle();
    if (size <= 0) {
        scePrintf(D_00727B00, size);
        sg2_fatalError(D_00727AC0, 0xF6, D_00727B38, D_00727B00, size);
    }
    if (strlen(name) >= 7) {
        scePrintf(D_00727B48);
    }
    if (strlen(name) >= 7) {
        sg2_fatalError(D_00727AC0, 0xF9, D_00727B38, D_0072C5B0);
    }
    for (;;) {
        if (D_0074FDC0.handle[D_0074FDC0.index] == sh_getNullHandle()) {
            break;
        }
        D_0074FDC0.index++;
        if (D_0074FDC0.index >= 0x200) {
            D_0074FDC0.index -= 0x200;
        }
        if (tries++ > 0x200) {
            scePrintf(D_00727B60, 0x200);
            sg2_fatalError(D_00727AC0, 0x105, D_00727B38, D_0072C5B8);
        }
    }
    serial = D_0074FDC0.serial;
    D_0074FDC0.serial = serial + 1;
    h = (serial << 10) | D_0074FDC0.index;
    if (D_0074FDC0.serial > 0x80000) {
        D_0074FDC0.serial -= 0x80000;
    }
    idx = h & 0x3FF;
    D_0074FDC0.handle[idx] = h;
    D_0074FDC0.ptr[idx] = Sg2MemAlloc(size, name);
    strcpy(D_0074FDC0.name[idx], name);
    if (old) {
        EIntr();
    }
    return h;
}
