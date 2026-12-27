/* Reads the chosen save file, unpacks it and hands its contents to the game. */
#include "save_names.h"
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

void MemoryCard_construct(Request *);
void MemoryCard_setFolder(Request *, const char *);
s32 MemoryCard_read(Request *, const char *, void *, s32);
void *MemoryManager_allocate(s32, const char *, const char *);
void MemoryManager_free(void *);
void gzinf_unpackInPlace(void *, s32, s32);
void OptionsKeeper_construct(KeptOptions *);
void OptionsKeeper_restore(KeptOptions *);
void OptionsKeeper_destruct(KeptOptions *);
void playStatus_resetGame(void);
void *getGameValues(void);
s32 Variables_read(void *, void *);
void mgsPlayStatus_loadCurrent(void);

static inline Request *storage(void)
{
    if (!D_0072C798) {
        MemoryCard_construct(&D_00771530);
        D_0072C798 = 1;
    }
    return &D_00771530;
}

void mgsSaveScreen_readStep(Screen *self)
{
    LoadState *state = &self->load;
    FileHeader header = state->slots[self->slot];

    switch (self->load.step) {
    case 0: {
        const char *path = MGS_FOLDER_NAME;
        MemoryCard_setFolder(storage(), path);
        if (!state->buffer)
            state->buffer = MemoryManager_allocate(0x8000, D_006FCE10, D_006FCDE0);
        ++state->step;
        break;
    }
    case 1: {
        char name[32];
        sprintf(name, MGS_SAVE_NAME, self->slot);
        SaveFile *buffer = state->buffer;
        s32 size = header.size + 0x10;
        if (MemoryCard_read(storage(), name, buffer, size) & 0xFF)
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
        gzinf_unpackInPlace(data, save->size, 0x8000);
        OptionsKeeper_construct(keep);
        playStatus_resetGame();
        result = Variables_read(getGameValues(), data);
        OptionsKeeper_restore(keep);
        if (result < 0) {
            state->step = 0;
            state->next = 0x17;
        }
        MemoryManager_free(state->buffer);
        state->buffer = 0;
        ++state->step;
        if (save->flags & 0x8000)
            self->flags |= 0x4000;
        else
            self->flags |= 0x8000;
        mgsPlayStatus_loadCurrent();
        third = save->third;
        second = save->second;
        flags = save->flags & 0x7FFF;
        D_00693A28.second = second;
        D_00693A28.third = third;
        D_00693A28.flags = flags;
        OptionsKeeper_destruct(keep);
        break;
    }
    case 4:
        state->step = 0;
        state->next = 0x11;
        break;
    }
}
