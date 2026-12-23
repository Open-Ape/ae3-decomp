/* Moves the work with the memory card on by one step. */
#include "mc_access.h"
#include "save_names.h"

typedef u64 Stamp;

struct GZDeflator {
    void *m_data;
    s32 m_size;
};
extern "C" s32 D_006923DC; /* number of the saved game that was used last */

/* Tells the menu that a game was loaded or saved. */
static inline void finish(McAccess *s, McFlag *flag)
{
    s32 current = s->index;
    *flag = true;
    /* matching device: publish the index after setting the completion flag. */
    asm("");
    D_006923DC = current;
}

/* The object that reads and writes the files of the card. */
struct Request {
    u8 pad[16];
    u8 ready;
    u8 gap[15];
    s32 result;
};

extern "C" {
extern Request D_00771530;
extern s8 D_0072C798;
extern char D_006F1EB0[], D_006F1EB8[], D_006F1EC0[], D_006F1ED0[];
void func_002565D8(Request *);
s32 func_00256BF8(Request *, const char *, s32, s32, CardFile *);
s32 func_00256B50(Request *, const char *);
s32 func_00256BA4(Request *, const char *);
s32 func_00256AD8(Request *, const char *, void *, s32);
s32 func_00256A60(Request *, const char *, void *, s32);
void func_00531CD0(McAccess *);
s32 func_005319A8(SaveData *, const void *, s32);
s32 snprintf(char *, u32, const char *, ...);
s32 strncmp(const char *, const char *, u32);
s32 strcmp(const char *, const char *);
u32 crc32(const void *, s32);
}

/* matching device: keep the state pointer as the base of the slot walks. */
#define SLOT_FIELD(i, field) \
    (*(__typeof__(s->slots[0].field) *)((u8 *)s->slots + (i) * sizeof(SaveSlot) + \
        (u32)&((SaveSlot *)0)->field))

extern "C" void func_0052FB10(McAccess *s)
{
    if (!D_0072C798) {
        func_002565D8(&D_00771530);
        D_0072C798 = 1;
    }
    Request *req = &D_00771530;
    if (!req->ready)
        return;

    char name[128];
    switch (s->step) {
    case MC_IDLE:
        break;
    case MC_LIST_FILES:
        if (func_00256BF8(req, D_006F1EB0, 0, 10, s->files))
            s->step = MC_CHECK_FILES;
        break;
    case MC_CHECK_FILES: {
        s32 n = req->result;
        if (n == -4) {
            if (s->operation != MC_SAVE) {
                s->error = n;
                s->fileCount = 0;
                s->found = false;
                s->step = MC_IDLE;
            } else if (func_00256B50(req, D_006F1EB8)) {
                func_00531CD0(s);
                s->step = MC_WRITE_ICON;
            }
        } else if (n < 0) {
#ifdef VERSION_SCPS_15096
            s->error = n;
            s->step = MC_IDLE;
#else
            if (n == -6 && s->operation == MC_SAVE)
                func_00256BA4(req, D_006F1EB8);
            else {
                s->error = n;
                s->step = MC_IDLE;
            }
#endif
        } else if (s->operation == MC_SAVE) {
            s->step = s->hasIcon ? MC_TRANSFER : MC_WRITE_ICON;
        } else {
            s->hasIconSys = false;
            s->hasIcon = false;
            s->chosen = 0;
            snprintf(name, sizeof(name), GAME_SAVE_NAME, s->index);
            for (s32 i = 0; i < n; i++) {
                u8 *base = (u8 *)s + sizeof(SaveSlot);
                CardFile *entry = &s->files[i];
                const char *file = entry->name;
                s32 cmp = strncmp(GAME_SAVE_NAME, file, 13);
                /* matching device: keep the next comparison argument in a0. */
                register char *ptr asm("$4") = name;
                if (!cmp) {
                    s32 id = entry->name[13] - '0';
                    if (!entry->name[14] && id >= 0 && id < MC_SLOTS && s->files[i].size == sizeof(SaveData)) {
                        union { CardTime bytes; Stamp value; } time;
                        time.bytes = s->files[i].modified;
                        /* matching device: form the timestamp address before the flag store. */
                        Stamp *dest = (Stamp *)(id * sizeof(SaveSlot) + (u32)base);
                        u8 *present = (u8 *)(id * sizeof(SaveSlot) + (u32)s);
                        asm("" : "+r"(present) : "r"(dest), "r"(ptr));
                        present[0x4C] = true;
                        dest[8] = time.value;
                    }
                }
                if (!strcmp(ptr, file))
                    s->chosen = &s->files[i];
                if (!strcmp(D_006F1EC0, file) && s->files[i].size == s->iconSysSize)
                    s->hasIconSys = true;
                if (!strcmp(D_006F1ED0, file) && s->files[i].size == s->iconSize)
                    s->hasIcon = true;
            }
            func_00531CD0(s);
            u8 *found = &s->found;
            *found = s->hasIconSys && s->hasIcon;
            s->step = MC_TRANSFER;
        }
        break;
    }
    case MC_WRITE_ICON:
        if (req->result < 0) {
            s->error = req->result;
            s->step = MC_IDLE;
        } else if (func_00256AD8(req, D_006F1ED0, s->icon, s->iconSize)) {
            s->step = MC_TRANSFER;
        } else {
            s->step = MC_IDLE;
            s->error = -4649;
        }
        break;
    case MC_TRANSFER:
        if (req->result < 0) {
            s->error = req->result;
            s->step = MC_IDLE;
        } else if (s->operation == MC_SAVE) {
            u8 started = false;
            for (s32 i = 0; i < MC_SLOTS; i++) {
                if (SLOT_FIELD(i, dirty)) {
                    snprintf(name, sizeof(name), GAME_SAVE_NAME, i);
                    if (func_00256AD8(req, name, SLOT_FIELD(i, save), sizeof(SaveData))) {
                        SLOT_FIELD(i, dirty) = false;
                        started = true;
                    } else {
                        s->step = MC_IDLE;
                        s->error = -4649;
                    }
                    break;
                }
            }
            if (!started) {
                snprintf(name, sizeof(name), GAME_SAVE_NAME, s->index);
                SaveData *work = (SaveData *)s->work;
                s32 size = s->backup->m_size;
                void *data = s->backup->m_data;
                func_005319A8(work, data, size);
                if (func_00256AD8(req, name, work, sizeof(SaveData))) {
                    *s->slots[s->index].save = *work;
                    s->step = s->hasIconSys ? MC_SAVED : MC_WRITE_ICON_SYS;
                } else {
                    s->step = MC_IDLE;
                    s->error = -4649;
                }
            }
        } else if ((u32)s->operation < MC_SAVE) {
            u8 started = false;
            for (s32 i = 0; i < MC_SLOTS; i++) {
                if (SLOT_FIELD(i, present) && !SLOT_FIELD(i, loaded)) {
                    snprintf(name, sizeof(name), GAME_SAVE_NAME, i);
                    if (func_00256A60(req, name, SLOT_FIELD(i, save), sizeof(SaveData))) {
                        SLOT_FIELD(i, loaded) = true;
                        started = true;
                    } else {
                        s->step = MC_IDLE;
                        s->error = -4649;
                    }
                    break;
                }
            }
            if (!started)
                s->step = MC_CHECK_SAVES;
        }
        break;
    case MC_WRITE_ICON_SYS:
        if (req->result < 0) {
            s->error = req->result;
            s->step = MC_IDLE;
        } else if (func_00256AD8(req, D_006F1EC0, s->iconSys, s->iconSysSize)) {
            s->step = MC_SAVED;
        } else {
            s->step = MC_IDLE;
            s->error = -4649;
        }
        break;
    case MC_LOADED:
        finish(s, s->loaded);
        s->step = MC_IDLE;
        break;
    case MC_SAVED:
        if (req->result < 0) {
            s->error = req->result;
            s->step = MC_IDLE;
        } else {
            finish(s, s->saved);
            s->step = MC_IDLE;
        }
        break;
    case MC_CHECK_SAVES:
        for (s32 i = 0; i < MC_SLOTS; i++) {
            SaveData *save = SLOT_FIELD(i, save);
            if (crc32(&save->magic, sizeof(SaveData) - sizeof(save->checksum)) != save->checksum) {
                SLOT_FIELD(i, dirty) = true;
                func_005319A8(SLOT_FIELD(i, save), 0, 0);
            }
        }
        s->step = MC_IDLE;
        break;
    }
}
