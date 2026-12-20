#include "common.h"

template <typename T>
class Iter2665D0 {
    T *cur;
public:
    explicit Iter2665D0(T *p) : cur(p) {}
    T &operator*() const { return *cur; }
    Iter2665D0 &operator++() { ++cur; return *this; }
    T *base() const { return cur; }
};

template <typename T>
inline bool operator!=(const Iter2665D0<T> &a, const Iter2665D0<T> &b) { return a.base() != b.base(); }

/* Partial scene layout inferred from the fields initialized here. */
struct Scene2665D0 {
    u8 pad0[0x20];
    void **start;
    void **finish;
    u8 pad28[0x14];
    u8 kind;
    u8 pad3D[0x27];
    s32 owner;
    u8 pad68[0x40];
    u8 name[4];
    u8 named;
    u8 padAD[0x23];

    Iter2665D0<void *> begin() { return Iter2665D0<void *>(start); }
    Iter2665D0<void *> end() { return Iter2665D0<void *>(finish); }
};

extern "C" {
extern Scene2665D0 *D_006496D8;
extern char D_006EC9B0[];
void func_00267004(void);
void func_00263748(Scene2665D0 *self, s32 arg);
void func_00265948(s32 owner, s32 a, s32 b);
void func_0036CDE0(void *dst, const char *src);
void func_002607C4(void *item);
void func_002665D0(s32 arg, s32 owner, u8 kind);
}

void func_002665D0(s32 arg, s32 owner, u8 kind)
{
    Scene2665D0 *scene;
    Scene2665D0 *made;

    func_00267004();
    made = new Scene2665D0;
    func_00263748(made, arg);
    made->kind = kind;
    /* matching device: set up a0 before publishing the scene and keep the store out of the call delay slot. */
    register s32 arg0 asm("a0") = owner;
    D_006496D8 = made;
    asm("" :: "r"(arg0) : "memory");
    func_00265948(arg0, 1, 1);
    scene = D_006496D8;
    scene->owner = owner;
    u8 *dst = scene->name;

    if (!scene->named) {
        func_0036CDE0(dst, D_006EC9B0);
        scene->named = 1;
    }
    for (Iter2665D0<void *> it = scene->begin(); it != scene->end(); ++it) {
        func_002607C4(*it);
    }
}
