// func_0035E7D8 and func_0035E8D0: constructor (base-object and complete-object copies) of the sound stream
// manager; it creates its two SoundStream::Hndl objects (the name is in the allocation tag at 0x00713EE8).
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"
#include "gcc/stddef.h"

void *operator new(size_t);

extern "C" {
extern s32 D_00697F54;
extern s32 D_00697F58;
extern const char D_00713EE8[]; // "SoundStream::Hndl::Hndl()"
extern const char D_00713F08[]; // "exst sts"
extern const char D_00713F18[]; // "debug/jp/sound/stream/"
extern void *func_0036EDAC(s32, const char *, const char *) throw();
}

struct Hndl {
    s32 f000;
    s32 f004;
    u8 pad008[4];
    void *status;
    u8 f010;
    u8 pad011[0x35F];
    bool f370;
    bool f371;
    s32 f374;
    bool f378;
    u8 pad379[0xB];
#ifdef VERSION_SCPS_15096
    s32 pad384; /* the older class has no start, end and file; it is 0x388 bytes long */
#else
    s32 start;
    s32 end;
    u8 file;
#endif
    Hndl()
    {
        f000 = 0;
        f004 = -1;
        status = 0;
        f370 = false;
        f374 = 100;
        f371 = false;
        f378 = false;
#ifndef VERSION_SCPS_15096
        start = 0;
        end = 0;
#endif
        status = func_0036EDAC(0x80, D_00713F08, D_00713EE8);
        f010 = false;
    }
};

struct HndlRef {
    Hndl *p;
    void operator=(Hndl *q) { p = q; }
};

struct Config {
    s32 f00;
    s32 f04;
    s32 f08;
    void *f0C;
    void *f10;
    bool f14;
    const char *path;
    s32 f1C;
#ifndef VERSION_SCPS_15096
    char archive[0x40]; /* the older class has no archive file */
#endif
    HndlRef hndl[2];
    s32 f68;
};

struct B_0035E7D8 {
    s32 f00;
    Config cfg;
    B_0035E7D8();
};

B_0035E7D8::B_0035E7D8()
{
    cfg.f10 = 0;
    cfg.f0C = 0;
    {
        register s32 q asm("$13") = D_00697F58 * 4; /* matching device: register pin */
        register s32 a asm("$14") = D_00697F54; /* matching device: register pin */
        __asm__("" : "+r"(q));
        cfg.f08 = q;
        f00 = 0x78;
        __asm__("" : "+r"(a) : "m"(cfg.f08), "m"(f00)); /* matching device: store order */
        cfg.f00 = a;
        s32 b = D_00697F58;
        __asm__("" : "+r"(b) : "m"(cfg.f00)); /* matching device: store order */
        cfg.f04 = b;
    }
    for (s32 i = 0; i < 2; i++) {
        __asm__("" : "+r"(i)); /* matching device: barrier (no strength reduction) */
        HndlRef *r = (HndlRef *)(i * 4 + (u32)&cfg + offsetof(Config, hndl));
        *r = new Hndl;
    }
    cfg.f14 = false;
    cfg.f68 = 0;
    cfg.f1C = 0;
    cfg.path = D_00713F18;
}
