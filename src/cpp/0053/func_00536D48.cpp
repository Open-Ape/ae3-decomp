#include "common.h"

/* Shows a named image on the pause menu's monitor. Two layout handles alternate: the current one is closed, then the
   other one is opened with the new name. An empty name only closes. Names are guesses from the strings and callees. */
struct Name {
    s128 low;
    s128 high;
};

struct LayoutManager {
    u8 pad0[0x1000];
};

typedef int Vec4 __attribute__((vector_size(16)));

struct Monitor {
    s32 unk0[4];
    s32 handles[2];
    s32 current;
};

struct PauseMenu {
    s32 unk0[3];
    Monitor monitor;
};

extern "C" {
extern LayoutManager *D_006A5B08;
extern const char D_006F32B0[]; /* "" */
extern const char D_006F39E8[]; /* "pausemenu" */
extern const char D_006F39F8[]; /* "monitor" */

void *_Znwj(u32);
int strcmp(const char *, const char *);
Name Octaword_fromText(const char *text);
void func_0038ADB4(LayoutManager *); /* constructor */
s32 func_0038AE10(LayoutManager *, s32, s32);
void func_0038B048(LayoutManager *, s32 handle);
void func_0038B5C0(LayoutManager *, s32 handle, const char *part, const char *image, const Name &layout);
s32 func_0038BB5C(LayoutManager *, s32 handle);
void func_0038BC98(LayoutManager *, s32 handle, Vec4);
s32 func_003704E8(s32);
void func_001E3F64(void *, s32);
void func_00536D48(PauseMenu *self, const char *image);
}

static inline LayoutManager *layoutManager() {
    if (!D_006A5B08) {
        LayoutManager *manager = (LayoutManager *)_Znwj(sizeof(LayoutManager));
        func_0038ADB4(manager);
        D_006A5B08 = manager;
    }
    return D_006A5B08;
}

/* matching device: packs two floats without moving them through the FPU. */
static inline Vec4 pack(f32 high, f32 low) {
    Vec4 result;
    __asm__("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

static inline Vec4 makeVec4(f32 x, f32 y, f32 z, f32 w) {
    return __builtin_mips5900_ppacw(pack(w, z), pack(y, x));
}

void func_00536D48(PauseMenu *self, const char *image) {
    LayoutManager *manager = layoutManager();
    /* The handles go through this pointer and the index through the menu, as in the game's code. */
    Monitor *monitor = &self->monitor;

    if (monitor->handles[self->monitor.current] != -1) {
        func_0038B048(layoutManager(), monitor->handles[self->monitor.current]);
        monitor->handles[self->monitor.current] = -1;
    }
    if (strcmp(D_006F32B0, image) == 0) {
        return;
    }

    self->monitor.current ^= 1;
    if (monitor->handles[self->monitor.current] != -1) {
        return;
    }
    monitor->handles[self->monitor.current] = func_0038AE10(manager, 5, 3);
    func_0038B5C0(manager, monitor->handles[self->monitor.current], D_006F39F8, image, Octaword_fromText(D_006F39E8));
    func_001E3F64((void *)func_003704E8(func_0038BB5C(manager, monitor->handles[self->monitor.current])), 0);
    func_0038BC98(manager, monitor->handles[self->monitor.current], makeVec4(0.49f, 0.65f, 0.0f, 1.0f));
}
