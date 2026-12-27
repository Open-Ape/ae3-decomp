#include "common.h"

extern "C" {
extern void *operator_new(s32);
extern s32 Sound_construct(void *);
extern void Sound_createState(void *);
extern s32 Sound_receiveFromIop(void *, s32, s32, s32);
extern s32 Sound_sendToIop(void *, s32, s32, s32);
extern s32 sg2_transferSpuToIop(s32, s32, s32);
extern s32 sg2_transferIopToSpuTwin(s32, s32, s32);
extern int sg2_getTransferState(s32);
/* matching device: keep the weak singleton load conditional. */
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern s32 D_006981D0;
}

namespace std {
template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }
}

struct Impl {
    s32 total;   /* 0x00 */
    s32 x04;
    s32 step;    /* 0x08 */
    s32 x0C;
    s32 dst;     /* 0x10 */
    s32 src;     /* 0x14 */
    s32 x18;
    /* matching device: reload state after each transition. */
    volatile s32 state;   /* 0x1C */
    s32 count;   /* 0x20 */
    s32 pos;     /* 0x24 */
    s32 handle;  /* 0x28 */
    s32 idle;    /* 0x2C */
    s32 loops;   /* 0x30 */
    u8 busy;     /* 0x34 */
};

struct Self {
    Impl *impl;
};

extern "C" s32 SpuCache_getLineSize(Self *);
extern "C" s32 SpuCache_getAddress(Self *);

static inline void *instance()
{
    if (D_006B3EB0 == 0) {
        void *p = operator_new(0x34);
        Sound_construct(p);
        D_006B3EB0 = p;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    return D_006B3EB0;
}

/* Exchanges the contents of the cache and of the sound memory, a line of 30720 bytes at a time; called once per frame,
 * or in a loop when somebody waits. */
extern "C" void SpuCache_updateExchange(Self *self, s32 mode)
{
    /* The Japanese version does not test D_006981D0. */
#ifdef VERSION_SCPS_15096
    /* matching device: the argument stays in its own register until the state is read, so that the copy fills the
       delay slot of the test. */
    register Self *argument asm("a0") = self;
    Impl *p = argument->impl;
    p->busy = 1;
    s32 state = p->state;
    /* matching device: an empty statement keeps the copy of the argument behind the read. */
    asm("" : "+r"(p), "+r"(argument));
    self = argument;
#else
    if (D_006981D0 == 0) {
        return;
    }
    Impl *p = self->impl;
    p->busy = 1;
    s32 state = p->state;
#endif
    if (state == 100) {
        p->idle++;
    } else {
        p->idle = 0;
    }
    switch (p->state) {
    case 100:
        if (p->count <= 0) {
            break;
        }
        p->pos = 0;
        p->handle = 0;
        p->count = (p->count - 1) & 1;
        p->state = 101;
    case 101: {
        Impl *q;
        s32 a0 = SpuCache_getLineSize(self);
        q = self->impl;
        if (q->pos < q->total) {
            s32 b = SpuCache_getAddress(self);
            q->handle = sg2_transferSpuToIop(self->impl->dst, b + self->impl->pos, a0);
            self->impl->state = 102;
        }
        break;
    }
    case 102:
        if (sg2_getTransferState(p->handle) != 0) {
            break;
        }
        self->impl->state = 103;
    case 103: {
        s32 a1 = SpuCache_getLineSize(self);
        Sound_receiveFromIop(instance(), self->impl->x0C, self->impl->dst, a1);
        self->impl->state = 104;
    }
    case 104: {
        Impl *q;
        s32 b;
        s32 a2 = SpuCache_getLineSize(self);
        q = self->impl;
        b = SpuCache_getAddress(self);
        {
            Impl *r = self->impl;
            s32 pos = r->pos;
            s32 to = b + pos;
            q->handle = sg2_transferIopToSpuTwin(r->src + pos, to, a2);
        }
        self->impl->state = 105;
        break;
    }
    case 105:
        if (sg2_getTransferState(p->handle) != 0) {
            break;
        }
        self->impl->state = 106;
    case 106: {
        Impl *q;
        s32 pct;
        s32 a3 = SpuCache_getLineSize(self);
        Sound_sendToIop(instance(), self->impl->x0C, self->impl->src + self->impl->pos, a3);
        {
            Impl *r = self->impl;
            r->pos += r->step;
            pct = r->pos * 100 / r->total;
        }
        pct = std::min(100, pct);
        a3 = SpuCache_getLineSize(self);
        q = self->impl;
        if (q->pos < q->total) {
            s32 b = SpuCache_getAddress(self);
            q->handle = sg2_transferSpuToIop(self->impl->dst, b + self->impl->pos, a3);
            self->impl->state = 102;
        } else {
            q->state = 100;
            q->loops++;
        }
        break;
    }
    }
}
