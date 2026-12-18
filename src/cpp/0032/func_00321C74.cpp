typedef int v4si __attribute__((vector_size(16)));
#include "common.h"
struct Name {
    v4si a, b;
};
struct Blob {
    s32 w[0x1A];
};
struct Host {
    virtual u8 *data();
};
extern "C" {
extern const Name D_007096A0;
extern s32 D_0069706C;
extern void *D_00649D60;
extern char D_007096D0[];
Name func_0035AB88(const char *) throw();
s32 func_00321990(Blob *, const Name &) throw();
void **func_0032161C(void) throw();
void func_0027242C(void *, void *) throw();
int func_003216BC(void) throw();
void func_0020B76C(void *, void *) throw();
}
struct B_0020AE70 {
    B_0020AE70(const char *kind, s32 size, const Name &n, s32 z) throw();
    virtual void key();
    u8 pad04[0x54];
};
extern "C" char D_006B1AD0[];
struct Link {
    void *vt;
    const char *label;
    s32 f8;
    void *owner;
    s32 f10;
};
struct V_006B1AE0 {
    void *owner;
    virtual void key();
};
struct C_006B1A90 : B_0020AE70 {
    Link link;
    C_006B1A90();
    virtual void key();
};

C_006B1A90::C_006B1A90() : B_0020AE70("AreaCamera", 0x70, func_0035AB88("AreaCamera"), 1)
{
    link.f10 = 0;
    link.f8 = 0xC8;
    D_0069706C = -1;
    link.label = D_007096D0;
    link.vt = D_006B1AD0;
    link.owner = this;
    Blob blob;
    Name copy = D_007096A0;
    if (func_00321990(&blob, copy)) {
        *(Blob *)(((Host *)func_0032161C())->data() + 0x26C) = blob;
    }
    V_006B1AE0 v;
    v.owner = this;
    func_0027242C(D_00649D60, &v);
    func_0020B76C((void *)func_003216BC(), &link);
}
