#include "common.h"

struct Owner;
struct Allocator;
struct FileBuf { void *data; s32 size; Allocator *alloc; };
struct O_0015F580 { u8 pad[0xF4]; s32 mode; };

struct Rep { u32 len, cap; s32 ref; };
struct Alloc { char pad; } __attribute__((aligned(16)));
struct String { char *p; };
struct Frame { String path; Alloc alloc; };

extern "C" {
extern Owner *D_0063D56C;
extern const char D_006CDDC8[];
extern char D_0072BFB4;
int func_0015FE7C(char *);
void func_0016F0CC(void **);
const char *func_0016F0D8(void **);
void func_00627128(String *, const char *, const Alloc *);
String &func_00627600(String *, const char *, u32);
u32 func_00627C68(const String *, const char *, u32, u32);
void func_00626D48(Rep *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(String *);
u32 strlen(const char *);
void *_Znwj(u32);
void _ZdlPv(void *);
void **func_001DD6B0();
void func_001DD930(FileBuf *, const char *, Allocator *, u8);
O_0015F580 *func_0015FAF4(Owner *, void *, s32, s32);
void func_001DDB60(void *);
}

static inline void release(String *s, Alloc *a)
{
    func_00626D48((Rep *)s->p - 1, a);
    func_00626C70(a);
    func_00626C68(s);
}

extern "C" O_0015F580 *func_00168634(const char *name)
{
    Frame f;
    Alloc *a = &f.alloc;
    void **dir = (void **)func_0015FE7C((char *)D_0063D56C);
    func_0016F0CC(dir);
    func_00627128(&f.path, func_0016F0D8(dir), a);
    func_00627600(&f.path, name, strlen(name));
    if (func_00627C68(&f.path, D_006CDDC8, 0, strlen(D_006CDDC8)) == (u32)-1) {
        func_00627600(&f.path, D_006CDDC8, strlen(D_006CDDC8));
    }
    /* matching device: reuse the filename register for the file buffer. */
    name = (const char *)_Znwj(sizeof(FileBuf));
    FileBuf *buf = (FileBuf *)name;
    f.path.p[((Rep *)f.path.p - 1)->len] = D_0072BFB4;
    const char *path = f.path.p;
    func_001DD930(buf, path, (Allocator *)func_001DD6B0(), 0);
    O_0015F580 *obj = func_0015FAF4(D_0063D56C, buf->data, buf->size, 0);
    func_001DDB60(buf);
    _ZdlPv(buf);
    if (!obj) {
        release(&f.path, a);
        return NULL;
    }
    obj->mode = 5;
    release(&f.path, a);
    return obj;
}
