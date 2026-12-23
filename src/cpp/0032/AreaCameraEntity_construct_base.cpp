typedef int v4si __attribute__((vector_size(16)));
#include "game/entity/AreaCameraEntity.h"
typedef simd::Octaword Name;
/* A name of two vectors: it is copied with other alias rules than Octaword. */
struct NameVectors {
    v4si a, b;
};
struct Blob {
    s32 w[0x1A];
};
struct Host {
    virtual u8 *data() throw();
};
extern "C" {
extern const NameVectors D_007096A0;
extern s32 D_0069706C;
extern void *D_00649D60;
extern char D_007096D0[];
Name Octaword_fromText(const char *) throw();
s32 func_00321990(Blob *, const NameVectors &) throw();
void **func_0032161C(void) throw();
void func_0027242C(void *, void *) throw();
int func_003216BC(void) throw();
void func_0020B76C(void *, void *) throw();
}
extern "C" char D_006B1AD0[];
struct V_006B1AE0 {
    void *owner;
    virtual void key();
};

AreaCameraEntity::AreaCameraEntity() : Entity("AreaCamera", 0x70, Octaword_fromText("AreaCamera"), 1)
{
    link.f10 = 0;
    link.priority = 0xC8;
    D_0069706C = -1;
    link.label = D_007096D0;
    link.methods = D_006B1AD0;
    link.owner = this;
    Blob blob;
    NameVectors copy = D_007096A0;
    if (func_00321990(&blob, copy)) {
        *(Blob *)(((Host *)func_0032161C())->data() + 0x26C) = blob;
    }
    V_006B1AE0 v;
    v.owner = this;
    func_0027242C(D_00649D60, &v);
    func_0020B76C((void *)func_003216BC(), &link);
}
