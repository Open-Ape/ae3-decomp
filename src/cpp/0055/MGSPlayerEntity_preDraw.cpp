#include "game/entity/MGSPlayerEntity.h"

typedef int Words __attribute__((vector_size(16)));
struct Matrix { Words x, y, z, pos; };
typedef simd::Octaword Name;
struct Status { s32 (**vt)(Status *); };

inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

extern "C" {
extern const Name D_007009E0, D_00700A00;
extern const char D_00700A20[], D_00700A30[], D_00700A40[], D_00700A50[], D_00700A60[];
void Puppet_preDraw(MGSPlayerBody *);
s32 EffectHandle_isAlive(u16 *);
void *Model_getMarks(void *);
void Matrix_construct(Matrix *);
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
void *EffectHandle_placement(u16 *);
void EffectPlacement_setMatrix(void *, const Matrix *);
void *debugConsoles_get();
void *DebugConsoles_getConsole(void *, s32);
void Console_moveTo(void *, s32, s32);
void Console_print(void *, const char *, ...);
s32 VectorText_construct(char *, s128, u8);
Matrix Puppet_markMatrixByName(MGSPlayerBody *, const Name &);
}

/* Keep the destination address live across the lookup, but copy the matrix through its owner. */
static inline void update(MGSPlayerEntity *self, u16 *effect, Matrix *dest, const Matrix &m)
{
    *(Matrix *)self->body.effect.matrix = m;
    EffectPlacement_setMatrix(EffectHandle_placement(effect), dest);
}

extern "C" void MGSPlayerEntity_preDraw(MGSPlayerEntity *self)
{
    self->position = self->body.modelPosition;
    MGSPlayerBody *body = &self->body;
    Puppet_preDraw(body);
    Matrix m;
    Name key;
    if (self->body.flags & 0x2000) {
        void *link = self->body.secondModel;
        u16 *effect = &self->body.effect.id;
        Matrix *dest = (Matrix *)self->body.effect.matrix;
        if (EffectHandle_isAlive(effect)) {
            void *model = Model_getMarks(link);
            key = D_007009E0;
            Matrix_construct(&m);
            LocatorSet_getMatrixByName(model, key, &m);
            update(self, effect, dest, m);
        }
    } else {
        u16 *effect = &self->body.effect.id;
        Matrix *dest = (Matrix *)self->body.effect.matrix;
        if (EffectHandle_isAlive(effect)) {
            key = D_00700A00;
            new (&m) Matrix(Puppet_markMatrixByName(body, key));
            update(self, effect, dest, m);
        }
    }

    void *window = DebugConsoles_getConsole(debugConsoles_get(), 2);
    Console_moveTo(window, 12, 0x174);
    char text[64];
    s32 value = (*(Status *)&self->status).vt[0]((Status *)&self->status);
    VectorText_construct(text, self->position, 1);
    Console_print(window, D_00700A20, text, value);
    VectorText_construct(text, body->direction, 1);
    Console_print(window, D_00700A30, text);
    if (body->debug & 4)
        Console_print(window, D_00700A40);
    else if (body->debug & 2)
        Console_print(window, D_00700A60);
    if (body->flags & 0x40000000)
        Console_print(window, D_00700A50);
}
