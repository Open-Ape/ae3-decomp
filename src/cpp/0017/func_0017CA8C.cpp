#include "common.h"

/* Inferred from the clip name parser, func_0023DEC0. */
struct ClipTag {
    s32 flags;
    const char *first;
    const char *last;
    const char *label;
    s32 count;
    f32 values[4];
};

struct ClipEntry {
    s32 model;
    const char *name;
};

enum {
    TAG_BEGIN = 0x2,
    TAG_END = 0x4,
    TAG_JUMP_FORWARD = 0x40,
    TAG_JUMP_BACK = 0x80
};

extern "C" {
s32 func_0017C9FC(const char *, const char *);
s32 func_0023DEC0(const char *, ClipTag *);
}

/* Returns the entry that follows `entry`, and whether it belongs to the current loop. */
extern "C" ClipEntry *func_0017CA8C(ClipEntry *entry, const ClipTag *tag, bool *looped)
{
    if (tag->flags & TAG_JUMP_BACK) {
        ClipEntry *e = entry;
        ClipTag cur = *tag;
        while (!func_0017C9FC(tag->label, e->name) && !(cur.flags & TAG_BEGIN)) {
            e--;
            func_0023DEC0(e->name, &cur);
        }
        *looped = false;
        return e;
    }
    if (tag->flags & TAG_JUMP_FORWARD) {
        ClipEntry *e = entry;
        ClipTag cur = *tag;
        while (!func_0017C9FC(tag->label, e->name) && !(cur.flags & TAG_END)) {
            e++;
            func_0023DEC0(e->name, &cur);
        }
        *looped = false;
        return e;
    }
    if (tag->flags & TAG_END) {
        ClipEntry *e = entry;
        ClipTag cur = *tag;
        while (!(cur.flags & TAG_BEGIN)) {
            e--;
            func_0023DEC0(e->name, &cur);
        }
        *looped = true;
        return e;
    }
    *looped = false;
    return entry + 1;
}
