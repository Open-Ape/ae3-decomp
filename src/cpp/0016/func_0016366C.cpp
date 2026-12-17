#include "common.h"

typedef struct { s128 q[5]; } Blk50;

struct Obj {
    Blk50 hdr;          /* 0x00 */
    u8 sub[0x54];       /* 0x50 */
    f32 fA4;            /* 0xA4 */
    u8 padA8[8];
    u8 bB0;             /* 0xB0 */
    u8 bB1;             /* 0xB1 */
    s16 hB2;            /* 0xB2 */
    s32 wB4;            /* 0xB4 */
    f32 fB8;            /* 0xB8 */
    f32 fBC;            /* 0xBC */
    s32 wC0;
    s32 wC4;
    s32 wC8;
    s32 wCC;
    s32 wD0;
    s32 wD4;
    s32 wD8;
    s32 wDC;
    u8 padE0[0x3C];
    void *p11C;         /* 0x11C */
    struct List *p120;         /* 0x120 */
    void *p124;         /* 0x124 */
    s32 w128;
    s32 w12C;
    s32 w130;
    s32 w134;
    f32 f138;
    u8 b13C;
    u8 b13D;
};

struct Src {
    u8 pad[0xD0];
    f32 fD0;
    u8 padD4[8];
    f32 fDC;
};

extern "C" {
void func_00441F40(void *);
void *func_0041B800(u32) throw();
void *malloc(u32) throw();
void *func_0044E280(s32) throw();
}
/* matching device: keep the backward link distinct from the typed forward link. */
struct Node { Node *next; void *prev; s32 data; };
/* matching device: preserve the temporary allocator lifetime. */
struct Alloc { Alloc() {} Alloc(const Alloc &) {} ~Alloc() {} };
struct List {
    Node *node;
    List(const Alloc & = Alloc())
    {
        Node *n = (Node *)malloc(12);
        if (n == 0) {
            n = (Node *)func_0044E280(12);
        }
        node = n;
        n->next = n;
        n->prev = n;
    }
};
inline void *operator new(unsigned int n) { return func_0041B800(n); }
extern "C" {
u32 func_0015F5EC(Src *);
void *func_0041B8B0(u32);
void func_001639D4(Obj *, u8);
void func_001643B8(Obj *);
}
extern "C" void func_0016366C(Obj *self, Src *src, Blk50 *hdr)
{
    f32 f;
    List *p;

    self->hdr = *hdr;
    f = 1.0f;
    func_00441F40(self->sub);
    self->bB0 = 0;
    self->wC8 = -1;
    self->bB1 = 0;
    self->hB2 = 0;
    self->wB4 = 0;
    self->fB8 = f;
    self->fBC = f;
    self->wC0 = 0;
    self->wC4 = 0;
    self->wCC = 0;
    self->wD0 = 0;
    self->wD4 = 0;
    self->wD8 = 0;
    self->wDC = 0;
    self->p11C = src;
    p = new List;
    self->f138 = -1.0f;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(self));
    self->p120 = p;
    self->fA4 = f;
    self->w128 = 0;
    self->w12C = 0;
    self->w130 = 0;
    self->w134 = 0;
    self->b13C = 0;
    self->b13D = 0;
    self->p124 = func_0041B8B0(func_0015F5EC(src));
    self->fBC = src->fD0;
    self->hB2 = (s32)src->fDC;
    func_001639D4(self, 0);
    func_001643B8(self);
}
