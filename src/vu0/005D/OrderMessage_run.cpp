/* Plays or queues a clip on the named actor. Built with -mvu0-use-vf1-vf31 like its neighbours. */
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/parts.h"

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };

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

struct MessagePipePart;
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
        return MatchLow(actor.q[0], copy, low, high) && sameName(actor.q[1], high);
    }
    bool IsClip(Name &copy, const Name &k) const
    {
        s128 low = k.q[0], high = k.q[1];
        return MatchLow(clip.q[0], copy, low, high) && sameName(clip.q[1], high);
    }
    bool IsLast() const { return emptyName(next.q[0]) && emptyName(next.q[1]); }
};

extern "C" {
extern const Name D_00717AA0, D_00717AC0;
extern const s128 D_00717730; /* "MessagePipe" */
extern const char D_00717718[], D_00717AE0[], D_00717B18[], D_00717B50[];
void mgsMetal_beginFight();
Entity *entities_find(const Name *);
void *scrollConsoles_find(const char *);
void *SHandle_h2p(void *);
void ScrollConsole_print(void *, const char *, ...);
s32 MessagePipe_has(MessagePipePart *, const Name &);
void MessagePipe_send(MessagePipePart *, const Name &);
void MessagePipe_sendTwoNames(MessagePipePart *, const Name &, const Name &, const Name &);
s32 OrderMessage_run(Action *self);
}

s32 OrderMessage_run(Action *self)
{
    /* The comparisons and the calls below share these three slots. */
    Name first, second, third;
    if (self->IsActor(first, D_00717AA0) && self->IsClip(second, D_00717AC0)) {
        mgsMetal_beginFight();
        return 1;
    }
    Entity *actor = entities_find(&self->actor);
    if (!actor) {
        ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_00717718)), D_00717AE0, &self->actor);
        return 0;
    }
    MessagePipePart *messages = (MessagePipePart *)actor->query(D_00717730);
    if (messages) {
        if (self->once && (second = self->clip, MessagePipe_has(messages, second))) {
            ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_00717718)), D_00717B18);
            return 0;
        }
        if (self->IsLast()) {
            second = self->clip;
            MessagePipe_send(messages, second);
        } else {
            third = self->clip;
            second = self->next;
            first = self->blend;
            MessagePipe_sendTwoNames(messages, third, second, first);
        }
        return 1;
    }
    ScrollConsole_print(SHandle_h2p(scrollConsoles_find(D_00717718)), D_00717B50, &self->actor);
    return 0;
}
