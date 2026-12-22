#include "common.h"
#include <stdio.h>

/* Inferred from the five file reads and the directory lookup helpers. */
typedef struct { u8 pad[16]; s32 size; u8 gap[12]; char name[32]; } DirectoryEntry;
typedef struct { s32 size, data[3]; } FileHeader;
typedef struct {
    FileHeader slots[5], current;
    s32 step, next, index, count, unknown70;
    s32 hasIcon, hasSystem, present;
    u32 mask;
#ifdef VERSION_SCPS_15096
    s32 unknown84[3];
    u8 gap[0x30];
#else
    s32 unknown84[3], error;
    u8 gap[0x2C];
#endif
    DirectoryEntry directory[10];
} LoadState;

typedef struct { u8 pad[0x20]; s32 result; } Request;
extern char D_00771530[];
extern s8 D_0072C798;
extern char D_006FCDA8[], D_006FCDB0[], D_006FCDB8[];
extern void func_002565D8(void *);
extern void func_002569E0(void *, const char *);
extern s32 func_00256BF8(void *, const char *, s32, s32, void *);
extern s32 func_00256A60(void *, const char *, void *, s32);
extern const char *func_002CF278(void);
extern const char *func_002CF2B8(void);
extern s32 func_0054EC8C(char *, const char *, s32);
extern s32 func_0054ED04(char *, const char *, s32, s32);

static inline Request *storage(void) {
    if (!D_0072C798) {
        func_002565D8(D_00771530);
        D_0072C798 = 1;
    }
    return (Request *)D_00771530;
}

static inline void clearSlots(LoadState *state) {
    s32 i;
    for (i = 0; i < 5; ++i)
        state->slots[i].size = 0;
}

void func_0054DBD8(char *self) {
    LoadState *state = (LoadState *)(self + 0x580);
    /* matching device: keep the name buffer at the quadword-aligned frame base. */
    char name[32] __attribute__((aligned(16)));
    FileHeader header;
    s32 i;

    switch (*(s32 *)(self + 0x5E0)) {
    case 0:
        clearSlots(state);
        ++state->step;
        break;
    case 1: {
#ifdef VERSION_SCPS_15096
        const char *path = "BISCPS-15096-M00";
#else
        const char *path = func_002CF278();
#endif
        Request *req = storage();
        void *out = state->directory;
        func_002569E0(req, path);
        const char *format = D_006FCDA8;
        if (func_00256BF8(storage(), format, 0, 10, out) & 0xFF)
            ++state->step;
        break;
    }
    case 2:
        if (storage()->result < 0) {
            clearSlots(state);
            state->step = 0;
            state->next = 3;
#ifndef VERSION_SCPS_15096
            state->error = storage()->result;
#endif
        } else {
            state->count = storage()->result;
            ++state->step;
#ifndef VERSION_SCPS_15096
            state->error = 0;
#endif
        }
        break;
    case 3:
        state->present = 1;
        /* matching device: retain the empty directory countdown. */
        for (i = 0; i < state->count; ++i) {}
        state->hasIcon = func_0054EC8C(self, D_006FCDB0, state->count);
        state->hasSystem = func_0054EC8C(self, D_006FCDB8, state->count);
        if (!func_0054ED04(self, D_006FCDB8, state->count, 0x3C4))
            state->hasSystem = 0;
#ifdef VERSION_SCPS_15096
        if (!func_0054ED04(self, D_006FCDB0, state->count, 0xEFB8))
#else
        if (!func_0054ED04(self, D_006FCDB0, state->count, 0xEDE6))
#endif
            state->hasIcon = 0;
        state->mask = 0;
        for (i = 0; i < 5; ++i) {
#ifdef VERSION_SCPS_15096
            sprintf(name, "BISCPS-15096-M0%d", i);
#else
            sprintf(name, func_002CF2B8(), i);
#endif
            if (func_0054EC8C(self, name, state->count))
                state->mask |= 1U << i;
            if (!func_0054ED04(self, name, state->count, 0x1000))
                state->mask &= ~(1U << i);
        }
        state->index = 0;
        ++state->step;
        break;
    case 4:
        if (state->index == 5) {
            state->step = 0;
            state->next = 3;
            break;
        }
#ifdef VERSION_SCPS_15096
        sprintf(name, "BISCPS-15096-M0%d", state->index);
#else
        sprintf(name, func_002CF2B8(), state->index);
#endif
        if (func_0054EC8C(self, name, state->count)) {
            FileHeader *slot = &state->slots[state->index];
            if (func_00256A60(storage(), name, slot, sizeof(FileHeader)) & 0xFF)
                ++state->step;
        } else {
            ++state->index;
        }
        break;
    case 5:
        if (storage()->result != 0) {
            state->slots[state->index].size = 0;
        } else {
            /* matching device: preserve the four-word stack copy. */
            header = state->slots[state->index];
            if (!state->hasSystem)
                state->slots[state->index].size = 0;
        }
        state->step = 4;
        ++state->index;
        break;
    }
}
