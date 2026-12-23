#include "common.h"

typedef int Words __attribute__((vector_size(16)));
struct Matrix { Words x, y, z, pos; };
struct Name { u128 lo, hi; };
struct Handle { u16 id, serial; };
struct Status { s32 (**vt)(Status *); };

/* The debug formats identify the position and direction. The matrix and handle
 * offsets follow from the two paths that update the same effect. */
struct Node {
    u8 pad[0x40];
    s128 position;
    u8 gap50[0x130];
    Matrix matrix;
    Handle effect;
    u8 gap1C4[0x5C];
    s128 direction;
    u8 gap230[0x4C4];
    u32 flags;
    u8 gap6F8[4];
    u32 status;
#ifdef VERSION_SCPS_15096
    u8 gap700[0x58];
#else
    u8 gap700[0x60];
#endif
    void *model;
};
struct Self {
    u8 pad[0x30];
    s128 position;
    u8 gap[0x18];
    Status status;
    u8 gap5C[0x14];
    Node node;
};

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern const Name D_007009E0, D_00700A00;
extern const char D_00700A20[], D_00700A30[], D_00700A40[], D_00700A50[], D_00700A60[];
void func_00278014(Node *);
s32 func_001651E4(Handle *);
void *func_00268AA4(void *);
void func_00441F40(Matrix *);
s32 func_002564AC(void *, const Name &, Matrix *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
void *func_0015BDE0();
void *func_0015BA58(void *, s32);
void func_0015BE88(void *, s32, s32);
void func_0015BE30(void *, const char *, ...);
s32 func_003596C0(char *, s128, u8);
Matrix func_00277E6C(Node *, const Name &);
}

/* Keep the destination address live across the lookup, but copy the matrix through its owner. */
static inline void update(Self *self, Handle *effect, Matrix *dest, const Matrix &m)
{
    self->node.matrix = m;
    func_0015DF6C(func_001652A8(effect), dest);
}

extern "C" void func_00550D90(Self *self)
{
    self->position = self->node.position;
    Node *node = &self->node;
    func_00278014(node);
    Matrix m;
    Name key;
    if (self->node.flags & 0x2000) {
        void *link = self->node.model;
        Handle *effect = &self->node.effect;
        Matrix *dest = &self->node.matrix;
        if (func_001651E4(effect)) {
            void *model = func_00268AA4(link);
            key = D_007009E0;
            func_00441F40(&m);
            func_002564AC(model, key, &m);
            update(self, effect, dest, m);
        }
    } else {
        Handle *effect = &self->node.effect;
        Matrix *dest = &self->node.matrix;
        if (func_001651E4(effect)) {
            key = D_00700A00;
            new (&m) Matrix(func_00277E6C(node, key));
            update(self, effect, dest, m);
        }
    }

    void *window = func_0015BA58(func_0015BDE0(), 2);
    func_0015BE88(window, 12, 0x174);
    char text[64];
    s32 value = self->status.vt[0](&self->status);
    func_003596C0(text, self->position, 1);
    func_0015BE30(window, D_00700A20, text, value);
    func_003596C0(text, node->direction, 1);
    func_0015BE30(window, D_00700A30, text);
    if (node->status & 4)
        func_0015BE30(window, D_00700A40);
    else if (node->status & 2)
        func_0015BE30(window, D_00700A60);
    if (node->flags & 0x40000000)
        func_0015BE30(window, D_00700A50);
}
