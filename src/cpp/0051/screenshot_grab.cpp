// func_0051EBE4 writes the picture on the screen to a file. It has "static void
// <unnamed>::ImageGrabber::getAndWrite(<unnamed>::FileWriter&, int, int)" (name from the game's own debug text at
// 0x006EE1A0) built in twice: for the whole picture, or, when there is little memory, for one quarter of it after the
// other. Its own name is unknown.
#include "common.h"

struct sceGsStoreImage { u8 pad[0x70]; } __attribute__((aligned(16)));

namespace {

struct FileWriter {
    const char *name;
    s32 file;
};

}

extern "C" {
extern s32 D_00649DC4; /* the height of the screen */
extern const char D_006EE1A0[];
extern const char D_006EE1F8[]; /* "ScreenShooter" */
s32 func_0036EED0(); /* the size of the largest free block of memory */
void *func_0036EDAC(s32 size, const char *name, const char *function);
void func_0036EDE8(void *);
s32 func_0051EF7C(FileWriter *, const void *data, s32 size);
void FlushCache(s32);
s32 sceGsSyncPath(s32, s32);
s32 sceGsSyncV(s32);
s32 sceGsSetDefStoreImage(sceGsStoreImage *, s16 sbp, s16 sbw, s16 spsm, s16 x, s16 y, s16 w, s16 h);
s32 sceGsExecStoreImage(sceGsStoreImage *, void *target);
}

namespace {

enum { SCREEN_WIDTH = 512, BYTES_PER_PIXEL = 3 };

struct ImageGrabber {
    static inline s32 bytes(s32 width, s32 height) { return width * height * BYTES_PER_PIXEL; }

    static inline void getAndWrite(FileWriter &writer, int y, int height)
    {
        sceGsStoreImage image;
        sceGsSyncPath(0, 0);
        sceGsSyncV(0);
        s32 size = bytes(SCREEN_WIDTH, height);
        void *pixels = func_0036EDAC(size, D_006EE1F8, D_006EE1A0);
        sceGsSetDefStoreImage(&image, 0, 8, 1, 0, y, SCREEN_WIDTH, height);
        FlushCache(0);
        sceGsExecStoreImage(&image, pixels);
        sceGsSyncPath(0, 0);
        sceGsSyncV(0);
        func_0051EF7C(&writer, pixels, size);
        func_0036EDE8(pixels);
    }
};

inline bool fits(s32 size) { return size < func_0036EED0(); }

}

extern "C" void func_0051EBE4(FileWriter *writer)
{
    s32 height = D_00649DC4;
    if (fits(ImageGrabber::bytes(SCREEN_WIDTH, height))) {
        ImageGrabber::getAndWrite(*writer, 0, height);
    } else {
        for (s32 i = 0; i < 4; i++)
            ImageGrabber::getAndWrite(*writer, i * height / 4, height / 4);
    }
}
