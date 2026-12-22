#include "common.h"

/* Entry and string layouts are inferred from the allocation and release calls. */
typedef struct {
    s32 file, a, b;
} Entry;

typedef struct {
    u8 pad[12];
    struct {
        u8 pad[64];
        Entry *entries[1];
    } table;
} Owner;

typedef struct {
    char *p;
    u8 pad[12];
} String;

typedef struct {
    s128 pad;
} Allocator;

extern u8 D_0072BFB4;
extern s8 D_0072C7A0;
extern char D_00771798[];
extern void func_0049A688(void *);
extern void func_00627128(String *, const char *, Allocator *);
extern void func_00252924(String *);
#ifdef VERSION_SCPS_15096
extern u8 func_001DB074(void *, u32 *, const char *, s32, s32);
#else
extern u8 func_001DB074(void *, u32 *, char *, s32, s32, s32, s32);
#endif
extern u8 func_001DA880(void *, s32, u8, s32);
extern u8 func_001DB6A4(void *, s32, s32 *);
extern u8 func_001DB798(void *, s32);
extern void func_00626D48(void *, Allocator *);
extern void func_00626C70(Allocator *);
extern void func_00626C68(String *);
extern void *_Znwj(u32);

/* matching device: expand the three cleanup calls at each return. */
static inline void release(String *s, Allocator *a)
{
    func_00626D48(s->p - 12, a);
    func_00626C70(a);
    func_00626C68(s);
}

/* matching device: -fforce-addr keeps the indexed slot address across the file calls. */
s32 func_002523F0(Owner *owner, const char *path, s32 a, s32 b)
{
    s32 i;

    for (i = 0; i < 1; ++i) {
        if (!owner->table.entries[i]) {
#ifdef VERSION_SCPS_15096
            u32 request;
            s32 file;
            Entry *entry;

            if (!D_0072C7A0) {
                func_0049A688(D_00771798);
                D_0072C7A0 = 1;
            }
            char *device = D_00771798;

            if (!func_001DB074(device, &request, path, 1, 0x1B6))
                return -1;
            func_001DA880(device, request, 1, 0);
            func_001DB6A4(device, request, &file);
            func_001DB798(device, request);
            if (file < 0)
                return file;
            entry = _Znwj(sizeof(Entry));
            entry->a = -1;
            entry->file = file;
            entry->b = -1;
            owner->table.entries[i] = entry;
#else
            String s;
            Allocator alloc;
            u32 request;
            s32 file;
            Entry *entry;

            if (!D_0072C7A0) {
                func_0049A688(D_00771798);
                D_0072C7A0 = 1;
            }
            char *device = D_00771798;

            func_00627128(&s, path, &alloc);
            func_00252924(&s);
            s.p[*(s32 *)(s.p - 12)] = D_0072BFB4;
            if (!func_001DB074(device, &request, s.p, 1, 0x1B6, a, b)) {
                release(&s, &alloc);
                return -1;
            }
            func_001DA880(device, request, 1, 0);
            func_001DB6A4(device, request, &file);
            func_001DB798(device, request);
            if (file < 0) {
                s32 error = file;
                release(&s, &alloc);
                return error;
            }
            entry = _Znwj(sizeof(Entry));
            entry->a = -1;
            entry->file = file;
            entry->b = -1;
            owner->table.entries[i] = entry;
            release(&s, &alloc);
#endif
            return i;
        }
    }
    return -1;
}
