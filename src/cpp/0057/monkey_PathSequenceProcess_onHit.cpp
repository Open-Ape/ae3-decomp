#include "common.h"

/* matching device: the non-volatile comparison lets the branch take the zero move. */
static inline int EqualZero(u128 v) {
    int result;
    asm("pceqw %0,%1,$0\n\t"
        "ppach %0,$0,%0\n\t"
        "nor %0,$0,%0\n\t"
        "sltiu %0,%0,1"
        : "=r"(result) : "r"(v));
    return result;
}

struct Task {
    virtual ~Task();
    virtual s32 check();
};

struct Key {
    u128 lo, hi;
};

/* The two-word comparison follows the ABI for a pointer to a member function. */
struct Action;
typedef void (Action::*Handler)();
struct Action {
    void *vt;
    void *owner;
    Handler handler;
    Task *task;
    s32 pad14;
    s32 count;
    u8 pad1C[0x34];
    Key key;
    u8 pad70[4];
    bool sent;
};

extern "C" {
extern Handler D_007081B8;
void trigger_set(Key *);

s32 monkey_PathSequenceProcess_onHit(Action *self) {
    s32 active = self->handler == D_007081B8;
    if (active & 0xFF) {
        if (self->count || self->sent) {
            return 0;
        }
        self->sent = true;
        /* matching device: keep the key pointer in t5 until the call. */
        register Key *key asm("t5") = &self->key;
        s32 empty = EqualZero(key->lo) && EqualZero(key->hi);
        if (!(empty & 0xFF)) {
            trigger_set(key);
        }
        return 1;
    }
    return self->task ? self->task->check() : 0;
}
}
