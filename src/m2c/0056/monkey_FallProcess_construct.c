#include "common.h"

/* The caller allocates 0x80 bytes and passes the low byte as the kind. */
typedef struct { s32 first, second; } Action;
typedef struct Owner Owner;
/* matching device: a packed enum keeps the kind store independent of the serial update. */
typedef enum { KIND_MIN, KIND_MAX = 255 } __attribute__((packed)) Kind;

typedef struct {
    void *table;
    Owner *owner;
    Kind kind;
    Action action;
    void *a, *b;
    s32 f1C;
    u8 flag;
    s128 x, y;
    s32 state;
    s128 key;
    u64 id;
} State;

extern u64 D_006A2F28;
extern Action D_00706B10;
extern u8 monkey_FallProcess_vtable[];

void monkey_FallProcess_construct(State *self, Owner *owner, s32 kind)
{
    u64 serial = D_006A2F28++;
    self->owner = owner;
    self->table = monkey_FallProcess_vtable;
    Action action = D_00706B10;
    self->action = action;
    self->x = 0;
    self->a = 0;
    self->b = 0;
    self->kind = (Kind)(u8)kind;
    self->f1C = 0;
    self->flag = 0;
    self->y = 0;
    self->state = 0;
    self->key = 0;
    self->id = serial;
}
