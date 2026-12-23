/* Plays or queues a clip on the named actor. Built with -mvu0-use-vf1-vf31 like its neighbours. */
#include "m2c_ee_packed.h"

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };

static inline s32 Same(s128 a, s128 b)
{
    u64 mask = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 r;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}

/* Copies the constant to the stack and compares its low half with the key. */
static inline s32 MatchLow(s128 key, Name &copy, s128 low, s128 &high)
{
    s128 equal = m2c_ee_pceqw(key, low);
    s128 packed;
    /* matching device: pack the comparison ahead of the first store. */
    __asm__("ppach %0,$0,%1" : "=r"(packed) : "r"(equal));
    copy.q[0] = low;
    s32 first;
    /* matching device: reduce the comparison to one flag once the low half is stored. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(first) : "r"((u64)packed), "m"(copy.q[0]));
    /* matching device: keep the last write in the branch delay slot. */
    __asm__("" : "+r"(high) : "r"(first));
    copy.q[1] = high;
    return first;
}

struct Clip;
struct Actor {
    virtual void slot0();
    virtual void slot1();
    virtual Clip *find(s128 kind);
};
/* Layout inferred from the name comparisons and the calls. Names are guesses. */
struct Action {
    u8 pad[0x50];
    Name clip, actor, next;
    bool once;
    u8 padB1[0xF];
    Name blend;

    bool IsActor(Name &copy, const Name &k) const
    {
        /* matching device: hold the low half in t5 during the comparison. */
        register s128 low asm("t5") = k.q[0];
        s128 high = k.q[1];
        return MatchLow(actor.q[0], copy, low, high) && Same(actor.q[1], high);
    }
    bool IsClip(Name &copy, const Name &k) const
    {
        s128 low = k.q[0], high = k.q[1];
        return MatchLow(clip.q[0], copy, low, high) && Same(clip.q[1], high);
    }
    bool IsLast() const { return Same(next.q[0], 0) && Same(next.q[1], 0); }
};

extern "C" {
extern const Name D_00717AA0, D_00717AC0;
extern const s128 D_00717730;
extern const char D_00717718[], D_00717AE0[], D_00717B18[], D_00717B50[];
void func_002C9E80();
Actor *entities_find_0020B130(const Name *);
void *func_001E11E8(const char *);
void *func_003704E8(void *);
void func_001E0D74(void *, const char *, ...);
s32 MessagePipe_has(Clip *, const Name &);
void MessagePipe_send(Clip *, const Name &);
void func_0037DAA8(Clip *, const Name &, const Name &, const Name &);
s32 func_005D3250(Action *self);
}

s32 func_005D3250(Action *self)
{
    /* The comparisons and the calls below share these three slots. */
    Name first, second, third;
    if (self->IsActor(first, D_00717AA0) && self->IsClip(second, D_00717AC0)) {
        func_002C9E80();
        return 1;
    }
    Actor *actor = entities_find_0020B130(&self->actor);
    if (!actor) {
        func_001E0D74(func_003704E8(func_001E11E8(D_00717718)), D_00717AE0, &self->actor);
        return 0;
    }
    Clip *clip = actor->find(D_00717730);
    if (clip) {
        if (self->once && (second = self->clip, MessagePipe_has(clip, second))) {
            func_001E0D74(func_003704E8(func_001E11E8(D_00717718)), D_00717B18);
            return 0;
        }
        if (self->IsLast()) {
            second = self->clip;
            MessagePipe_send(clip, second);
        } else {
            third = self->clip;
            second = self->next;
            first = self->blend;
            func_0037DAA8(clip, third, second, first);
        }
        return 1;
    }
    func_001E0D74(func_003704E8(func_001E11E8(D_00717718)), D_00717B50, &self->actor);
    return 0;
}
