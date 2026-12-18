#include "common.h"

typedef struct { s32 state; void *first; void *second; void *parent; } Node;
typedef struct { void *table; u8 b4, b5, b6, b7; Node *node; s32 x, y; } Owner;
typedef struct { u8 pad[8]; s32 count; char text[1]; } Pool;
extern Pool D_00772900;
extern char D_006DC408[], D_006AD828[];
extern s32 D_0063F9BC;
void *_Znwj(u32);
int func_003705AC(void);
void func_00626F38(void *, void *, void *);
void func_00626C70(void *);
void func_00626F40(void *);
void *func_00627248(void *, const char *, u32);
int sprintf(char *, const char *, ...);
u32 strlen(const char *);

void func_001EF240(Owner *self)
{
    u8 tmp[16] __attribute__((aligned(16)));
    char name[32] __attribute__((aligned(16)));

    self->table = D_006AD828;
    /* matching device: distinguish the fresh node from the pool and owner. */
    Node *__restrict__ n = _Znwj(16);
    n->state = 0;
    Pool *pool = &D_00772900;
    /* matching device: keep the incremented count in t6 through the pool update. */
    register s32 count asm("t6") = pool->count + 1;
    asm("" : "+r"(count));
    pool->count = count;
    func_00626F38(&n->first, pool->text, tmp);
    func_00626C70(tmp);
    func_00626F40(&n->second);

    n->parent = self;
    self->node = n;
    /* matching device: reset the node after linking it to its owner. */
    asm("sw $0,%0" : "=m"(n->state) : "m"(self->node));

    self->b4 = 0;
    self->b5 = 0;
    self->y = func_003705AC();
    s32 field = func_003705AC();
    s32 id = D_0063F9BC;
    /* matching device: load the identifier before storing the second field. */
    asm("" : "+r"(id));
    self->x = field;
    self->b6 = 0;
    self->b7 = 0;

    sprintf(name, D_006DC408, id);
    void *first = &self->node->first;
    func_00627248(first, name, strlen(name));
    D_0063F9BC++;
}
