#include "common.h"

/* Inferred from the directory scan and the six fixed-size save buffers. */
struct Time { u8 bytes[8]; };
typedef u64 Stamp;
struct Entry {
    Time created, modified;
    s32 size;
    u8 pad[12];
    char name[32];
};
struct Save {
    u32 checksum;
    u8 bytes[0x27FC];
};
struct Slot {
    Save *data;
    u8 present, loaded, dirty;
    Stamp modified;
};
struct Buffer {
    void *data;
    s32 size;
};
extern "C" s32 D_006923DC;
struct State {
    s32 mode, step, unk8, index;
    Entry *entries, *selected;
    s32 count;
    Buffer system, icon;
    Buffer *input;
    Save *work;
    bool *saved, *completed;
    u8 unk3C;
    u8 complete, hasIcon, hasSystem;
    s32 error;
    Slot slots[6];

    void finish(bool *flag)
    {
        s32 current = index;
        *flag = true;
        /* matching device: publish the index after setting the completion flag. */
        asm("");
        D_006923DC = current;
    }
};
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
s32 func_00256BF8(Request *, const char *, s32, s32, Entry *);
s32 func_00256B50(Request *, const char *);
s32 func_00256BA4(Request *, const char *);
s32 func_00256AD8(Request *, const char *, void *, s32);
s32 func_00256A60(Request *, const char *, void *, s32);
void func_00531CD0(State *);
const char *func_0029BC98();
s32 func_005319A8(Save *, void *, s32);
s32 snprintf(char *, u32, const char *, ...);
s32 strncmp(const char *, const char *, u32);
s32 strcmp(const char *, const char *);
u32 crc32(const void *, s32);
}

/* The format of the save file names. The older version has one language, so it reads the format directly. */
#ifdef VERSION_SCPS_15096
extern "C" const char *const D_006923B4;
#define SAVE_NAME D_006923B4
#else
#define SAVE_NAME func_0029BC98()
#endif

/* matching device: keep the state pointer as the base of the slot walks. */
#define SLOT_FIELD(i, field) \
    (*(__typeof__(s->slots[0].field) *)((u8 *)s->slots + (i) * sizeof(Slot) + \
        (u32)&((Slot *)0)->field))

extern "C" void func_0052FB10(State *s)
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
    case 0:
        break;
    case 1:
        if (func_00256BF8(req, D_006F1EB0, 0, 10, s->entries))
            s->step = 2;
        break;
    case 2: {
        s32 n = req->result;
        if (n == -4) {
            if (s->mode != 2) {
                s->error = n;
                s->count = 0;
                s->complete = false;
                s->step = 0;
            } else if (func_00256B50(req, D_006F1EB8)) {
                func_00531CD0(s);
                s->step = 3;
            }
        } else if (n < 0) {
#ifdef VERSION_SCPS_15096
            s->error = n;
            s->step = 0;
#else
            if (n == -6 && s->mode == 2)
                func_00256BA4(req, D_006F1EB8);
            else {
                s->error = n;
                s->step = 0;
            }
#endif
        } else if (s->mode == 2) {
            s->step = s->hasIcon ? 4 : 3;
        } else {
            s->hasSystem = false;
            s->hasIcon = false;
            s->selected = 0;
            snprintf(name, sizeof(name), SAVE_NAME, s->index);
            for (s32 i = 0; i < n; i++) {
                u8 *base = (u8 *)s + sizeof(Slot);
                Entry *entry = &s->entries[i];
                const char *file = entry->name;
                s32 cmp = strncmp(SAVE_NAME, file, 13);
                /* matching device: keep the next comparison argument in a0. */
                register char *ptr asm("$4") = name;
                if (!cmp) {
                    s32 id = entry->name[13] - '0';
                    if (!entry->name[14] && id >= 0 && id < 6 && s->entries[i].size == sizeof(Save)) {
                        union { Time bytes; Stamp value; } time;
                        time.bytes = s->entries[i].modified;
                        /* matching device: form the timestamp address before the flag store. */
                        Stamp *dest = (Stamp *)(id * sizeof(Slot) + (u32)base);
                        u8 *present = (u8 *)(id * sizeof(Slot) + (u32)s);
                        asm("" : "+r"(present) : "r"(dest), "r"(ptr));
                        present[0x4C] = true;
                        dest[8] = time.value;
                    }
                }
                if (!strcmp(ptr, file))
                    s->selected = &s->entries[i];
                if (!strcmp(D_006F1EC0, file) && s->entries[i].size == s->system.size)
                    s->hasSystem = true;
                if (!strcmp(D_006F1ED0, file) && s->entries[i].size == s->icon.size)
                    s->hasIcon = true;
            }
            func_00531CD0(s);
            u8 *complete = &s->complete;
            *complete = s->hasSystem && s->hasIcon;
            s->step = 4;
        }
        break;
    }
    case 3:
        if (req->result < 0) {
            s->error = req->result;
            s->step = 0;
        } else if (func_00256AD8(req, D_006F1ED0, s->icon.data, s->icon.size)) {
            s->step = 4;
        } else {
            s->step = 0;
            s->error = -4649;
        }
        break;
    case 4:
        if (req->result < 0) {
            s->error = req->result;
            s->step = 0;
        } else if (s->mode == 2) {
            u8 started = false;
            for (s32 i = 0; i < 6; i++) {
                if (SLOT_FIELD(i, dirty)) {
                    snprintf(name, sizeof(name), SAVE_NAME, i);
                    if (func_00256AD8(req, name, SLOT_FIELD(i, data), sizeof(Save))) {
                        SLOT_FIELD(i, dirty) = false;
                        started = true;
                    } else {
                        s->step = 0;
                        s->error = -4649;
                    }
                    break;
                }
            }
            if (!started) {
                snprintf(name, sizeof(name), SAVE_NAME, s->index);
                Save *work = s->work;
                s32 size = s->input->size;
                void *data = s->input->data;
                func_005319A8(work, data, size);
                if (func_00256AD8(req, name, work, sizeof(Save))) {
                    *s->slots[s->index].data = *work;
                    s->step = s->hasSystem ? 7 : 5;
                } else {
                    s->step = 0;
                    s->error = -4649;
                }
            }
        } else if ((u32)s->mode < 2) {
            u8 started = false;
            for (s32 i = 0; i < 6; i++) {
                if (SLOT_FIELD(i, present) && !SLOT_FIELD(i, loaded)) {
                    snprintf(name, sizeof(name), SAVE_NAME, i);
                    if (func_00256A60(req, name, SLOT_FIELD(i, data), sizeof(Save))) {
                        SLOT_FIELD(i, loaded) = true;
                        started = true;
                    } else {
                        s->step = 0;
                        s->error = -4649;
                    }
                    break;
                }
            }
            if (!started)
                s->step = 8;
        }
        break;
    case 5:
        if (req->result < 0) {
            s->error = req->result;
            s->step = 0;
        } else if (func_00256AD8(req, D_006F1EC0, s->system.data, s->system.size)) {
            s->step = 7;
        } else {
            s->step = 0;
            s->error = -4649;
        }
        break;
    case 6:
        s->finish(s->saved);
        s->step = 0;
        break;
    case 7:
        if (req->result < 0) {
            s->error = req->result;
            s->step = 0;
        } else {
            s->finish(s->completed);
            s->step = 0;
        }
        break;
    case 8:
        for (s32 i = 0; i < 6; i++) {
            Save *data = SLOT_FIELD(i, data);
            if (crc32(data->bytes, sizeof(data->bytes)) != data->checksum) {
                SLOT_FIELD(i, dirty) = true;
                func_005319A8(SLOT_FIELD(i, data), 0, 0);
            }
        }
        s->step = 0;
        break;
    }
}
