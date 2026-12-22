/* Reads the chosen save file, unpacks it and hands its contents to the game. */
#include "common.h"
#include <stdio.h>

/* Inferred from the save read steps and the header fields used by the save writer. */
typedef struct { s32 size, data[3]; } FileHeader;
typedef struct {
    s32 size, first, second;
    s16 third;
    s16 flags;
    u8 data[1];
} SaveFile;
typedef struct {
    FileHeader slots[5], current;
    s32 step, next, index, count, unknown70;
    s32 hasIcon, hasSystem, present;
    u32 mask;
#ifdef VERSION_SCPS_15096
    s32 unknown84[6];
#else
    s32 unknown84[7];
#endif
    SaveFile *buffer;
} LoadState;
typedef struct {
    u8 pad[0x560];
    s32 slot;           /* 560 */
    u8 pad564[8];
    s32 flags;          /* 56C */
    u8 pad570[0x10];
    LoadState load;     /* 580 */
} Screen;
typedef struct { u8 pad[0x20]; s32 result; } Request;
typedef struct { u8 pad[0x24]; s32 flags, second, third; } Settings;
typedef struct { void *kept; } KeptOptions;

extern s8 D_0072C798;
extern Request D_00771530;
extern Settings D_00693A28;
extern const char D_006FCE10[], D_006FCDE0[];

const char *func_002CF278(void);
const char *func_002CF2B8(void);
void func_002565D8(Request *);
void func_002569E0(Request *, const char *);
s32 func_00256A60(Request *, const char *, void *, s32);
void *func_0036EDAC(s32, const char *, const char *);
void func_0036EDE8(void *);
void func_0036CC58(void *, s32, s32);
void func_00271A94(KeptOptions *);
void func_00271B0C(KeptOptions *);
void func_00271AF4(KeptOptions *);
void func_002707C8(void);
void *func_002716BC(void);
s32 func_003713E0(void *, void *);
void func_002C3EE0(void);

static inline Request *storage(void)
{
    if (!D_0072C798) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    return &D_00771530;
}

void func_0054E108(Screen *self)
{
    LoadState *state = &self->load;
    FileHeader header = state->slots[self->slot];

    switch (self->load.step) {
    case 0: {
#ifdef VERSION_SCPS_15096
        const char *path = "BISCPS-15096-M00";
#else
        const char *path = func_002CF278();
#endif
        func_002569E0(storage(), path);
        if (!state->buffer)
            state->buffer = func_0036EDAC(0x8000, D_006FCE10, D_006FCDE0);
        ++state->step;
        break;
    }
    case 1: {
        char name[32];
#ifdef VERSION_SCPS_15096
        sprintf(name, "BISCPS-15096-M0%d", self->slot);
#else
        sprintf(name, func_002CF2B8(), self->slot);
#endif
        SaveFile *buffer = state->buffer;
        s32 size = header.size + 0x10;
        if (func_00256A60(storage(), name, buffer, size) & 0xFF)
            ++state->step;
        break;
    }
    case 2:
        if (storage()->result == 0) {
            ++state->step;
        } else {
            state->step = 0;
            state->next = 0x17;
        }
        break;
    case 3: {
        KeptOptions kept;
        /* matching device: the address is held in one variable for the three calls. */
        KeptOptions *keep = &kept;
        SaveFile *save = state->buffer;
        void *data = save->data;
        s32 result, flags, second, third;
        func_0036CC58(data, save->size, 0x8000);
        func_00271A94(keep);
        func_002707C8();
        result = func_003713E0(func_002716BC(), data);
        func_00271B0C(keep);
        if (result < 0) {
            state->step = 0;
            state->next = 0x17;
        }
        func_0036EDE8(state->buffer);
        state->buffer = 0;
        ++state->step;
        if (save->flags & 0x8000)
            self->flags |= 0x4000;
        else
            self->flags |= 0x8000;
        func_002C3EE0();
        third = save->third;
        second = save->second;
        flags = save->flags & 0x7FFF;
        D_00693A28.second = second;
        D_00693A28.third = third;
        D_00693A28.flags = flags;
        func_00271AF4(keep);
        break;
    }
    case 4:
        state->step = 0;
        state->next = 0x11;
        break;
    }
}
