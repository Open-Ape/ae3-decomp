#include "common.h"
#include "name_compare.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    bool operator==(const Name &n) const {
        return sameName(a, n.a) && sameName(b, n.b);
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
int getPlayer(void);
Name Octaword_fromText(const char *);
f32 luaParam_getNumber(const char *, f32);
void luaParam_setNamespaceFromEntity(s32);
extern s64 D_006A2F28;
extern char D_0071B5A0[], D_0071B5B0[], D_0071BC10[];
extern s128 D_0071BBF0, D_0071BC00;
}

/* matching device: pack the low words of two lanes. */
#define pair(a, b) ({ s128 r; __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b)); r; })

/* Hits the player if the object is set to do so, as a shot or as fire, with the strength dmgpow, 10 if not set. */
extern "C" void RangeSwitchEntity_hitPlayer(s32 a, s32 b, const Name &key)
{
    Name n = key;
    s128 value = (s128)__builtin_mips5900_ppacw((v4si)pair(0.0f, 0.0f), (v4si)pair(1.0f, 0.0f));
    if (getPlayer()) {
        luaParam_setNamespaceFromEntity(a);
        f32 scale = luaParam_getNumber(D_0071BC10, 10.0f);
        if (n == Octaword_fromText(D_0071B5A0)) {
            Actor *actor = (Actor *)getPlayer();
            Hit hit;
            Hit *msg = &hit;
            s64 serial = D_006A2F28++;
            hit.zero = 0;
            hit.v = value;
            hit.value = scale;
            hit.kind = D_0071BBF0;
            msg->serial = serial;
            actor->vt->fire(actor, a, b, msg);
        } else if (n == Octaword_fromText(D_0071B5B0)) {
            Actor *actor = (Actor *)getPlayer();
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
