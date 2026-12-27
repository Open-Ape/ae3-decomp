#include "save_names.h"
#include <stdio.h>

/* Inferred from the five file reads and the directory lookup helpers. */
typedef struct { u8 pad[16]; s32 size; u8 gap[12]; char name[32]; } DirectoryEntry;
typedef struct { s32 size, data[3]; } FileHeader;
typedef struct {
    FileHeader slots[5], current;
    s32 step, next, index, count, unknown70;
    s32 hasIcon, hasSystem, present;
    u32 mask;
    s32 unknown84[3];
#ifdef VERSION_SCPS_15096
    u8 gap[0x30]; /* no error number here; the directory is at the same place */
#else
    s32 error;
    u8 gap[0x2C];
#endif
    DirectoryEntry directory[10];
} LoadState;

/* Only the later versions keep the error number. */
#ifdef VERSION_SCPS_15096
#define KEEP_ERROR(state, number)
#else
#define KEEP_ERROR(state, number) (state)->error = (number)
#endif

typedef struct { u8 pad[0x20]; s32 result; } Request;
extern char D_00771530[];
extern s8 D_0072C798;
extern char D_006FCDA8[], D_006FCDB0[], D_006FCDB8[];
extern void MemoryCard_construct(void *);
extern void MemoryCard_setFolder(void *, const char *);
extern s32 MemoryCard_list(void *, const char *, s32, s32, void *);
extern s32 MemoryCard_read(void *, const char *, void *, s32);
extern s32 mgsSaveScreen_hasFile(char *, const char *, s32);
extern s32 mgsSaveScreen_hasFileOfSize(char *, const char *, s32, s32);

static inline Request *storage(void) {
    if (!D_0072C798) {
        MemoryCard_construct(D_00771530);
        D_0072C798 = 1;
    }
    return (Request *)D_00771530;
}

/* The icon file of the older version is larger. */
#ifdef VERSION_SCPS_15096
enum { ICON_SIZE = 0xEFB8 };
#else
enum { ICON_SIZE = 0xEDE6 };
#endif

static inline void clearSlots(LoadState *state) {
    s32 i;
    for (i = 0; i < 5; ++i)
        state->slots[i].size = 0;
}

/* Looks through the folder on the memory card in several steps, one per call: which files exist, whether they have the
 * right size, and what their headers say. */
void mgsSaveScreen_checkStep(char *self) {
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
        const char *path = MGS_FOLDER_NAME;
        Request *req = storage();
        void *out = state->directory;
        MemoryCard_setFolder(req, path);
        const char *format = D_006FCDA8;
        if (MemoryCard_list(storage(), format, 0, 10, out) & 0xFF)
            ++state->step;
        break;
    }
    case 2:
        if (storage()->result < 0) {
            clearSlots(state);
            state->step = 0;
            state->next = 3;
            KEEP_ERROR(state, storage()->result);
        } else {
            state->count = storage()->result;
            ++state->step;
            KEEP_ERROR(state, 0);
        }
        break;
    case 3:
        state->present = 1;
        /* matching device: retain the empty directory countdown. */
        for (i = 0; i < state->count; ++i) {}
        state->hasIcon = mgsSaveScreen_hasFile(self, D_006FCDB0, state->count);
        state->hasSystem = mgsSaveScreen_hasFile(self, D_006FCDB8, state->count);
        if (!mgsSaveScreen_hasFileOfSize(self, D_006FCDB8, state->count, 0x3C4))
            state->hasSystem = 0;
        if (!mgsSaveScreen_hasFileOfSize(self, D_006FCDB0, state->count, ICON_SIZE))
            state->hasIcon = 0;
        state->mask = 0;
        for (i = 0; i < 5; ++i) {
            sprintf(name, MGS_SAVE_NAME, i);
            if (mgsSaveScreen_hasFile(self, name, state->count))
                state->mask |= 1U << i;
            if (!mgsSaveScreen_hasFileOfSize(self, name, state->count, 0x1000))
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
        sprintf(name, MGS_SAVE_NAME, state->index);
        if (mgsSaveScreen_hasFile(self, name, state->count)) {
            FileHeader *slot = &state->slots[state->index];
            if (MemoryCard_read(storage(), name, slot, sizeof(FileHeader)) & 0xFF)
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
