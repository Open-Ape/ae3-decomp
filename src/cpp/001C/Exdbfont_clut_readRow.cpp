#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; s32 i20, i24, i28; };

extern "C" {
extern char D_006D91A0[];
extern char D_006D91A8[];
extern char D_006D91B0[];
extern char D_006D91B8[];
extern char D_006D91C0[];
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills one text colour: its name and its blue, green and red part, 255 if a cell is empty. */
extern "C" void Exdbfont_clut_readRow(void *self, Out *out, void *x)
{
    out->name = exdb_getName(x, D_006D91A8, Octaword_fromText(D_006D91A0));
    out->i20 = exdb_getInt(x, D_006D91B0, 0xFF);
    out->i24 = exdb_getInt(x, D_006D91B8, 0xFF);
    out->i28 = exdb_getInt(x, D_006D91C0, 0xFF);
}
