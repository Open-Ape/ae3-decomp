#include "common.h"

typedef struct {
    u16 hash;
    u16 idx;
} FsEnt;

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 unk4;
    s32 unk8;
    char name[1];
} FsRec;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u16 count;
    u16 pad12;
    s32 recOff;
    s32 dataOff;
    s32 unk1C;
    FsEnt ents[1];
} FsTbl;

u32 func_001004A8(char *);
char *func_00100600(char *);
char *func_001005A4(char *, char *);
s32 func_00100654(u8 *, u8 *, char *, char *);
s32 strcmp(const char *, const char *);

FsRec *func_0010070C(FsTbl *t, char *path) {
    s32 lo = 0;
    s32 hi = t->count;
    s32 mid;
    s32 i;
    u32 hash;
    char *name;
    u8 *recs;
    u8 *data;
    FsEnt *e;
    FsRec *rec;
    u32 off;

    if (*path == '/') {
        do {
            path++;
        } while (*path == '/');
    }
    hash = func_001004A8(path);
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (hash == t->ents[mid].hash) {
            i = mid - 1;
            name = func_00100600(path);
            recs = (u8 *)t + t->recOff;
            data = (u8 *)t + t->dataOff;
            for (;;) {
                if (i < 0) {
                    break;
                }
                if (t->ents[i].hash != hash) {
                    break;
                }
                mid = i;
                i--;
            }
            for (i = mid; i < t->count; i++) {
                e = &t->ents[i];
                if (e->hash != hash) {
                    break;
                }
                rec = (FsRec *)(recs + e->idx * 4);
                if (strcmp(name, rec->name) == 0) {
                    off = rec->unk2;
                    if (func_00100654(data, data + off, path, func_001005A4(path, name)) == 0) {
                        return rec;
                    }
                }
            }
            return 0;
        }
        if (hash < t->ents[mid].hash) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return 0;
}
