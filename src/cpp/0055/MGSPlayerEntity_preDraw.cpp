#include "game/entity/MGSPlayerEntity.h"

typedef int Words __attribute__((vector_size(16)));
struct Matrix { Words x, y, z, pos; };
typedef simd::Octaword Name;
struct Status { s32 (**vt)(Status *); };

inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

extern "C" {
extern const Name D_007009E0, D_00700A00;
extern const char D_00700A20[], D_00700A30[], D_00700A40[], D_00700A50[], D_00700A60[];
void func_00278014(MGSPlayerBody *);
s32 func_001651E4(u16 *);
void *func_00268AA4(void *);
void func_00441F40(Matrix *);
s32 func_002564AC(void *, const Name &, Matrix *);
void *func_001652A8(u16 *);
void func_0015DF6C(void *, const Matrix *);
void *func_0015BDE0();
void *func_0015BA58(void *, s32);
void func_0015BE88(void *, s32, s32);
void func_0015BE30(void *, const char *, ...);
s32 func_003596C0(char *, s128, u8);
Matrix func_00277E6C(MGSPlayerBody *, const Name &);
}

/* Keep the destination address live across the lookup, but copy the matrix through its owner. */
static inline void update(MGSPlayerEntity *self, u16 *effect, Matrix *dest, const Matrix &m)
{
    *(Matrix *)self->body.effect.matrix = m;
    func_0015DF6C(func_001652A8(effect), dest);
}

extern "C" void MGSPlayerEntity_preDraw(MGSPlayerEntity *self)
{
    *(s128 *)&self->position = (s128)self->body.modelPosition;
    MGSPlayerBody *body = &self->body;
    func_00278014(body);
    Matrix m;
    Name key;
    if (self->body.flags & 0x2000) {
        void *link = self->body.secondModel;
        u16 *effect = &self->body.effect.id;
        Matrix *dest = (Matrix *)self->body.effect.matrix;
        if (func_001651E4(effect)) {
            void *model = func_00268AA4(link);
            key = D_007009E0;
            func_00441F40(&m);
            func_002564AC(model, key, &m);
            update(self, effect, dest, m);
        }
    } else {
        u16 *effect = &self->body.effect.id;
        Matrix *dest = (Matrix *)self->body.effect.matrix;
        if (func_001651E4(effect)) {
            key = D_00700A00;
            new (&m) Matrix(func_00277E6C(body, key));
            update(self, effect, dest, m);
        }
    }

    void *window = func_0015BA58(func_0015BDE0(), 2);
    func_0015BE88(window, 12, 0x174);
    char text[64];
    s32 value = (*(Status *)&self->status).vt[0]((Status *)&self->status);
    func_003596C0(text, (s128)self->position, 1);
    func_0015BE30(window, D_00700A20, text, value);
    func_003596C0(text, (s128)body->direction, 1);
    func_0015BE30(window, D_00700A30, text);
    if (body->debug & 4)
        func_0015BE30(window, D_00700A40);
    else if (body->debug & 2)
        func_0015BE30(window, D_00700A60);
    if (body->flags & 0x40000000)
        func_0015BE30(window, D_00700A50);
}
