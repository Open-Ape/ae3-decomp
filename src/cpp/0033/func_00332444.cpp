#include "common.h"

typedef int Words __attribute__((vector_size(16)));

struct Name { char text[32]; } __attribute__((aligned(16)));
struct Table { u8 pair[12][2]; };
struct Face { s32 model, current, next; };

static inline Words maxWords(s32 a, s32 b)
{
    Words r;
    /* matching device: pmaxw on two ints; no C form selects it. */
    asm("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline Words minWords(s32 a, s32 b)
{
    Words r;
    /* matching device: pminw on two ints; no C form selects it. */
    asm("pminw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline s32 lowWord(Words v)
{
    s32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

extern "C" {
extern const Table D_0070DEF0;
extern const Name D_0070DF10, D_0070DF30;
extern const char D_0070DF50[];
extern const char *D_00697180[];
s32 func_00350970();
s32 func_00350988();
/* matching device: the matched definition returns the address as s32; here it is read as a pointer to signed char. */
const s8 *func_00350BE8(s32);
/* matching device: the matched definition also returns its first argument; declared void here because the unused result
   changes the order of the argument moves. */
void func_00350C18(Name *, const char *, s32, s32, const char *);
/* matching device: the matched definition takes the name addresses as s32. */
u8 func_0026B06C(s32, Name *, Name *, Name *, s32);
}

/* Applies the requested expression: picks the eye and mouth textures and swaps them on the player's face. */
extern "C" void func_00332444(Face *self)
{
    Table table = D_0070DEF0;
    if (self->next >= 0 && self->current != self->next) {
        self->current = self->next;
        Words index = minWords(lowWord(maxWords(self->next, 0)), 11);
        s32 player = func_00350970();
        s32 suit = func_00350988();
        Name base, eyes, mouth;
        func_00350C18(&base, D_0070DF50, player, suit, D_00697180[0]);
        func_00350C18(&eyes, D_0070DF50, player, suit, D_00697180[table.pair[lowWord(index)][0]]);
        func_00350C18(&mouth, D_0070DF50, player, suit, D_00697180[table.pair[lowWord(index)][1]]);
        Name sortMouth = D_0070DF10;
        Name sortFace = D_0070DF30;
        s32 letter = *func_00350BE8(player);
        sortMouth.text[12] = letter;
        sortFace.text[12] = letter;
        func_0026B06C(self->model, &base, &eyes, &sortFace, 0);
        func_0026B06C(self->model, &base, &mouth, &sortMouth, 0);
    }
}
