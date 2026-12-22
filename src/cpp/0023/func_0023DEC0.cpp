#include "common.h"

/* Playback options of an animation clip. The layout is inferred from the letters below. */
struct ClipTag {
    s32 flags;
    const char *first;
    const char *last;
    const char *label;
    s32 count;
    f32 time;
    f32 unk18;
    f32 rate;
    f32 unk20;
};

extern "C" {
void *memset(void *, int, unsigned int);
s32 islower(s32);
s32 isdigit(s32);
void func_0023D90C(ClipTag *);
f32 func_0023D9D0(const char **);
}

/* Parses the option letters in a clip name. Returns 0, or minus the position of the first bad one. */
extern "C" s32 func_0023DEC0(const char *name, ClipTag *tag)
{
    const char *p;
    memset(tag, 0, sizeof(ClipTag));
    func_0023D90C(tag);
    p = name;
    while (u8 c = *p) {
        if (p == name && !islower((s8)c)) {
            while (*p && *p != ':')
                p++;
            if (*p == ':')
                p++;
            if (!*p)
                break;
        }
        switch (*p++) {
        case 'b':
            tag->flags |= 2;
            break;
        case 'e':
            tag->flags |= 4;
            break;
        case 'i':
            if (tag->flags & 0x400)
                return name - p;
            tag->flags |= 0x400;
            tag->unk20 = func_0023D9D0(&p);
            break;
        default:
            return name - p;
        case 'j':
            switch (*p++) {
            case 'f':
                tag->flags |= 0x40;
                break;
            case 'b':
                tag->flags |= 0x80;
                break;
            default:
                return name - p;
            }
            if ((tag->flags & 0xC0) == 0xC0)
                return name - p;
            tag->label = p;
            while (*p && *p != ':')
                p++;
            if (*p)
                p++;
            break;
        case 'l': {
            if (tag->flags & 0x10)
                return name - p;
            tag->flags |= 8;
            s32 n = 0;
            while (isdigit(*p)) {
                n = n * 10 + *p - '0';
                p++;
            }
            tag->count = n;
            break;
        }
        case 'p':
            if (tag->flags & 0x100)
                return name - p;
            tag->flags |= 0x100;
            tag->unk18 = func_0023D9D0(&p);
            break;
        case 'r':
            if (tag->flags & 0x200)
                return name - p;
            tag->flags |= 0x200;
            tag->rate = func_0023D9D0(&p);
            break;
        case 's':
            switch (*p++) {
            case 'f':
                tag->first = p;
                break;
            case 'l':
                tag->last = p;
                break;
            default:
                return name - p;
            }
            tag->flags |= 0x20;
            while (*p && *p != ':')
                p++;
            if (*p)
                p++;
            break;
        case 't':
            if (tag->flags & 8)
                return name - p;
            tag->flags |= 0x10;
            tag->time = func_0023D9D0(&p);
            break;
        }
    }
    if (!(tag->flags & 0x18)) {
        tag->flags |= 8;
        tag->count = 1;
    }
    return 0;
}
