#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));

static inline int Same(u128 a, u128 b) {
    v4si c = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    v8hi h = __builtin_mips5900_ppach((v8hi)(u128)0, (v8hi)c);
    int result;
    /* matching device: test the packed comparison with nor and sltiu. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(h));
    return result;
}

struct Name {
    u128 a, b;
    bool operator==(const Name &n) const {
        return Same(a, n.a) && Same(b, n.b);
    }
};

/* Inferred from the writes before each virtual call. The dispatch receives a pair of vectors, a scale, a message type and a serial number. */
struct Hit {
    s128 v, zero;
    f32 value;
    s128 kind;
    s64 serial;
};
struct Actor { struct Vtable *vt; };
struct Vtable {
    char pad[24];
    s32 (*fire)(Actor *, s32, s32, Hit *);
};
extern "C" {
int func_00221644(void);
Name func_0035AB88(const char *);
f32 func_0037B960(const char *, f32);
void func_0037C384(s32);
extern s64 D_006A2F28;
extern char D_0071B5A0[], D_0071B5B0[], D_0071BC10[];
extern s128 D_0071BBF0, D_0071BC00;
}

/* matching device: pack the low words of two lanes. */
#define pair(a, b) ({ s128 r; __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

extern "C" void func_00605748(s32 a, s32 b, const Name &key)
{
    Name n = key;
    s128 value = (s128)__builtin_mips5900_ppacw((v4si)pair(0.0f, 0.0f), (v4si)pair(1.0f, 0.0f));
    if (func_00221644()) {
        func_0037C384(a);
        f32 scale = func_0037B960(D_0071BC10, 10.0f);
        if (n == func_0035AB88(D_0071B5A0)) {
            Actor *actor = (Actor *)func_00221644();
            Hit hit;
            Hit *msg = &hit;
            s64 serial = D_006A2F28++;
            hit.zero = 0;
            hit.v = value;
            hit.value = scale;
            hit.kind = D_0071BBF0;
            msg->serial = serial;
            actor->vt->fire(actor, a, b, msg);
        } else if (n == func_0035AB88(D_0071B5B0)) {
            Actor *actor = (Actor *)func_00221644();
            Hit hit;
            Hit *msg = &hit;
            s64 serial = D_006A2F28++;
            hit.zero = 0;
            hit.v = value;
            hit.value = scale;
            hit.kind = D_0071BC00;
            msg->serial = serial;
            actor->vt->fire(actor, a, b, msg);
        }
    }
}
