#include "common.h"

/* Two-player (?) cursor/key state update: steps the replay/record stream at +0x3C, feeds both
 * key slots to func_0051785C, converts each slot's two stick bytes into positions and records
 * the results in D_006496F8[2], then appends slot 0's key to the recorder at +0x38. */

typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { f32 x, y; } Vec2;
typedef struct { u16 id; u8 a, b, c, d; } Key6;
typedef struct { s32 id; s32 val; Vec2 p0; Vec2 p1; } Out;
typedef struct { u8 pad[8]; s32 val; Key6 key; u8 pad2[0x1C - 0x12]; } Sub;
typedef struct { u8 on; s32 val; } Flag;
#ifdef VERSION_SCPS_15096
/* The records are kept in a fixed buffer: the recorder writes it out when it is full, the player refills it. */
typedef struct { Key6 data[64]; s32 n; s32 file; } Rec2;
typedef struct { Key6 data[64]; u8 last; s32 n; s32 idx; } Rec1;
#else
typedef struct { u8 pad[4]; Key6 *data; s32 n; } Rec2;
typedef struct { u8 pad[0xC]; Key6 *data; s32 n; s32 idx; } Rec1;
#endif
typedef struct {
    Sub s[2];   /* 0x00, 0x1C */
    Rec2 *r38;  /* 0x38 */
    Rec1 *r3C;  /* 0x3C */
    Flag f40;   /* 0x40 */
    Flag f48;   /* 0x48 */
} Ctl;

extern Ctl *D_00649728;
extern Out D_006496F8[2];

s32 func_0051785C(Sub *s, Flag *f, Key6 *k);
Vec4 func_00517788(u8 a, u8 b);

#ifdef VERSION_SCPS_15096
s32 sceWrite(s32, const void *, s32);
void func_JP_0050A80C(Rec1 *r); /* advance, reading the next part of the file when needed */

static inline void Append(Rec2 *r, Key6 *key) {
    Key6 *e = r->data;
    e += r->n++;
    *e = *key;
}

static inline u8 AtEnd(Rec1 *r) {
    return r->last && r->idx == r->n;
}

static inline Key6 *Cur(Rec1 *r) {
    if (!AtEnd(r) && r->idx >= 0) {
        return &r->data[r->idx];
    }
    return NULL;
}

static inline Key6 *Next(Rec1 *r) {
    if (!AtEnd(r) && r->idx >= 0) {
        s32 next = r->idx + 1;
        return &r->data[next];
    }
    return NULL;
}
#else
static inline void Advance(Rec1 *r) {
    if (r->idx < r->n) {
        r->idx++;
    }
}

static inline Key6 *Cur(Rec1 *r) {
    if (r->idx >= 0 && r->idx < r->n) {
        return &r->data[r->idx];
    }
    return NULL;
}
#endif

void func_0026EB34(void) {
    Rec2 *r2;

    if (D_00649728->r3C != NULL) {
#ifdef VERSION_SCPS_15096
        func_JP_0050A80C(D_00649728->r3C);
        func_0051785C(&D_00649728->s[0], &D_00649728->f40, Cur(D_00649728->r3C));
        func_0051785C(&D_00649728->s[1], &D_00649728->f48, Next(D_00649728->r3C));
#else
        Advance(D_00649728->r3C);
        func_0051785C(&D_00649728->s[0], &D_00649728->f40, Cur(D_00649728->r3C));
        func_0051785C(&D_00649728->s[1], &D_00649728->f48, NULL);
#endif
    } else {
        func_0051785C(&D_00649728->s[0], &D_00649728->f40, NULL);
        func_0051785C(&D_00649728->s[1], &D_00649728->f48, NULL);
    }

    {
        Vec4 a, b;
        Out o;
        Ctl *g = D_00649728;
        a = func_00517788(g->s[0].key.a, g->s[0].key.b);
        b = func_00517788(g->s[0].key.c, g->s[0].key.d);
        o.p0.x = a.x;
        o.p0.y = a.y;
        o.p1.x = b.x;
        o.p1.y = b.y;
        {
            s32 val = g->s[0].val;
            s32 id = g->s[0].key.id;
            o.id = id;
            o.val = val;
        }
        *D_006496F8 = o;
    }
    {
        Vec4 a, b;
        Out o;
        Ctl *g = D_00649728;
        a = func_00517788(g->s[1].key.a, g->s[1].key.b);
        b = func_00517788(g->s[1].key.c, g->s[1].key.d);
        o.p0.x = a.x;
        o.p0.y = a.y;
        o.p1.x = b.x;
        o.p1.y = b.y;
        {
            s32 id = g->s[1].key.id;
            s32 val = g->s[1].val;
            o.id = id;
            o.val = val;
        }
        *(D_006496F8 + 1) = o;
    }

    r2 = D_00649728->r38;
#ifdef VERSION_SCPS_15096
    if (r2 != NULL) {
        Append(r2, &D_00649728->s[0].key);
        Append(r2, &D_00649728->s[1].key);
        if (r2->n >= 64) {
            sceWrite(r2->file, r2->data, r2->n * 6);
            r2->n = 0;
        }
    }
#else
    if (r2 != NULL && r2->n < 0x1C20) {
        Key6 *e = r2->data;
        e += r2->n++;
        *e = D_00649728->s[0].key;
    }
#endif
    {
        Ctl *h = D_00649728;
        h->f40.on = 0;
        h->f40.val = 0;
        h->f48.on = 0;
        h->f48.val = 0;
    }
}
