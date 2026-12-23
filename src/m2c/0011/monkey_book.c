#include "common.h"

extern char D_006C51C0[], D_006C51D0[], D_006C51E0[], D_006C5208[];
extern char D_006C5210[], D_006C5220[], D_006C5240[];
extern void *D_0064968C;
extern void *func_00252E1C(void);
extern int func_00252C18(void *);
extern int func_00252B3C(void *, char *, int, int);
extern void func_0024DA28(void *);
extern void func_00252BC4(void *, void *, char *, char *);
extern void *func_0024DC84(void *, char *);
extern s32 func_0024DC9C(void *, char *);
extern void func_001E825C(void *, int, char *, int);
extern void *func_0041B800(int);
extern void MonkeyDB_construct(void *, void *, int, int);
extern void func_0024DAC0(void *);

static inline void load_book(u8 *flags) {
    void *manager, *data, *db;
    int size;
    u8 files[16];
    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    manager = func_00252E1C();
    func_00252B3C(manager, D_006C51E0, func_00252C18(manager), 0);
    func_0024DA28(files);
    func_00252BC4(manager, files, D_006C51D0, D_006C5208);
    void *text = func_0024DC84(files, D_006C51C0);
    int length = func_0024DC9C(files, D_006C51C0);
    func_001E825C(text, length, D_006C51C0, 2);
    func_00252B3C(manager, D_006C5220, func_00252C18(manager), 0);
    func_00252BC4(manager, files, D_006C51D0, D_006C5240);
    data = func_0024DC84(files, D_006C5210);
    size = func_0024DC9C(files, D_006C5210);
    db = func_0041B800(8);
    MonkeyDB_construct(db, data, size, 2);
    D_0064968C = db;
    func_0024DAC0(files);
}

void func_001188D4(u8 *flags) { load_book(flags); }
void func_00118A30(u8 *flags) { load_book(flags); }
