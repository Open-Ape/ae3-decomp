#include "common.h"
#include "game/entity/MGSDogTagEntity.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef struct { s128 a, b; } Name;

void Entity_kill(void *);
s32 *getGameValues(void);
void mgsStatus_showItemName(s128, s32);
v4si mgsPlayer_getPosition(void);
Name Octaword_fromText(const char *);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
s32 Variables_getNumber(void *, const Name *);
void Variables_setNumber(s32 *, const Name *, s32);
f32 Vector_dot(Vec, Vec);
int sprintf(char *, const char *, ...);
extern const char D_006FA128[];
extern const char D_006FA138[];

static inline s128 Subtract(s128 a, s128 b)
{
    Vec x = (Vec)a;
    Vec y = (Vec)b;

    return (s128)__builtin_mips5900_vsub(15, x, y, x);
}

void MGSDogTagEntity_interact(MGSDogTagEntity *self)
{
    struct {
        char text[0x20];
        Name name;
    } tmp;
    s128 *position = &self->place;
    Vec reference;
    s128 delta;
    s32 *table;

    if (self->flags & 2) {
        reference = (Vec)(s128)mgsPlayer_getPosition();
        __asm__("" : "+j"(reference) : : "memory"); /* matching device: transfer the vector before the load. */
        delta = Subtract(self->position, (s128)reference);
        if (Vector_dot((Vec)delta, (Vec)delta) < 25.0f) {
            sprintf(tmp.text, D_006FA128, self->number);
            table = getGameValues();
            tmp.name = Octaword_fromText(tmp.text);
            Variables_getNumber(table, &tmp.name);
            table = getGameValues();
            tmp.name = Octaword_fromText(tmp.text);
            Variables_setNumber(table, &tmp.name, 1);
            tmp.name = Octaword_fromText(D_006FA138);
            sound_playAt(&tmp.name, *position, 0x40, 0x40, 0, 0, 0, 1.0f);
            mgsStatus_showItemName(self->place, 9);
            Entity_kill(self);
        }
    }
}
