#include "common.h"

typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
} CdlFile;

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} CdRMode;

extern s32 D_0072D59C;
extern char **D_0072D598;

extern void func_003CF1F0(char *, s16 *);
extern s32 func_003CF1A8(char *);
extern void func_003CF218(u32, u8 *, s32 *);
extern s32 sceCdSearchFile(CdlFile *, char *);
extern s32 sceCdRead(u32, u32, void *, CdRMode *);
extern s32 sceCdSync(s32);

void func_003CEF80(s32 argc, char **argv, s16 *a, s16 *b, s16 *c, s16 *d, s16 *e, u8 *key,
                   u8 *dst, u32 *buf)
{
    CdlFile file;
    CdRMode mode;
    s32 step;
    s32 k;

    D_0072D59C = argc;
    D_0072D598 = argv;
    if (argc >= 6) {
        func_003CF1F0(argv[1], a);
        func_003CF1F0(argv[2], b);
        func_003CF1F0(argv[3], c);
        func_003CF1F0(argv[4], d);
        func_003CF1F0(argv[5], e);
    }
    if (argc >= 12 && buf != NULL && dst != NULL && key != NULL && (*c == 2 || *c == 3)) {
        for (argc = 0; argc < 8; argc++)
            key[argc] = argv[9][argc];
        if (sceCdSearchFile(&file, argv[10]) == 1) {
            mode.trycount = 50;
            mode.spindlctrl = 0;
            mode.datapattern = 0;
            mode.pad = 0;
            sceCdRead(file.lsn, file.size >> 11, buf, &mode);
            sceCdSync(0);
            k = func_003CF1A8(argv[11]);
            for (argc = 0; argc < 0x10000; argc++) {
                func_003CF218(buf[k], dst + argc, &step);
                k += step;
            }
        }
    }
}
