/*
 * A part of ../screen_shot.cpp. It stands alone because it matches only with the option -fforce-addr (build.flags).
 */
#include "game/screen/screen_shot.h"
#include "game/screen/screen.h"
#include "file_system.h"

/* The renderer, as far as it is needed here. */
struct Renderer {
    u8 unknown_00[0x28];
    void *layer;                /* 0x28: the drawing list that the offset of the picture is written into */
};

/* How FileSystem_wait waits. */
enum { UNTIL_DONE = 1 };

extern "C" {
extern Renderer *renderContexts;
bool FileSystem_close(FileSystem *, s32 *operation, s32 file);         /* closes a file */
bool FileSystem_wait(FileSystem *, s32 operation, u8 how, s32);       /* waits */
bool FileSystem_getResult(FileSystem *, s32 operation, s32 *result);
bool FileSystem_release(FileSystem *, s32 operation);                    /* gives the number back */
/* the drawing list of a layer: the place of its end, and its new end */
u32 RenderContext_beginFirstPacket(void *layer);
s32 RenderContext_endFirstPacket(void *layer, s32 end);

/* Closes the file and waits for it. */
static inline void closeFile(FileWriter &writer)
{
    s32 operation;
    s32 result;
    FileSystem *files = fileSystem();
    if (FileSystem_close(files, &operation, writer.file) && FileSystem_wait(files, operation, UNTIL_DONE, 0))
        FileSystem_getResult(files, operation, &result);
    FileSystem_release(files, operation);
    writer.file = -1;
}

/* Writes the picture of the last frame and moves the next one: four rows of four places, each a quarter of a pixel apart. With step 0
 * there is no picture yet; the file is made with the first one. */
s32 FineShot_takeNext(FineShot *self)
{
    if (self->step > 0) {
        if (self->step == 1)
            FileWriter_open(&self->writer, true);
        FileWriter_grabScreen(&self->writer);
    }
    self->step++;
    if (self->step == FINE_SHOT_PICTURES + 1) {
        closeFile(self->writer);
        screen_setOffset(0, 0);
        self->step = -1;
        return 0;
    }

    s32 i = self->step - 1;
    screen_setOffset((i & 3) * 4 - 6, (i >> 2) * 4 - 6);
    void *layer = renderContexts->layer;
    /* matching device: the end of the packet stays in the register that it was returned in. */
    register u64 *end asm("v0") = screen_addDrawEnvironment((void *)RenderContext_beginFirstPacket(layer));
    asm("" : "+r"(end));
    RenderContext_endFirstPacket(layer, (s32)end);
    return 1;
}

}
