#include "common.h"

struct Name { u128 a, b; };
struct Out { Name name; f32 f[21]; s32 i74; };

extern "C" {
extern char D_006DA278[];
extern char D_006DA280[];
extern char D_006DA288[];
extern char D_006DA298[];
extern char D_006DA2A8[];
extern char D_006DA2B8[];
extern char D_006DA2C8[];
extern char D_006DA2D8[];
extern char D_006DA2E8[];
extern char D_006DA2F8[];
extern char D_006DA308[];
extern char D_006DA310[];
extern char D_006DA320[];
extern char D_006DA330[];
extern char D_006DA340[];
extern char D_006DA350[];
extern char D_006DA360[];
extern char D_006DA370[];
extern char D_006DA380[];
extern char D_006DA390[];
extern char D_006DA3A0[];
extern char D_006DA3B0[];
extern char D_006DA3C0[];
extern char D_006DA3D0[];

Name Octaword_fromText(const char *s) throw();
Name exdb_getName(void *x, const char *s, Name n) throw();
f32 exdb_getFloat(void *x, const char *s, f32 def) throw();
s32 exdb_getInt(void *x, const char *s, s32 def) throw();
}

/* Fills the settings of one vehicle from the file: attack, hp and speed values for each of seven transformations,
 * default 1, and its life, default 100. */
extern "C" void ExdbVehicleConfig_readRow(void *self, Out *out, void *x)
{
    f32 d = 1.0f;

    out->name = exdb_getName(x, D_006DA280, Octaword_fromText(D_006DA278));
    out->f[0] = exdb_getFloat(x, D_006DA288, d);
    out->f[1] = exdb_getFloat(x, D_006DA298, d);
    out->f[2] = exdb_getFloat(x, D_006DA2A8, d);
    out->f[3] = exdb_getFloat(x, D_006DA2B8, d);
    out->f[4] = exdb_getFloat(x, D_006DA2C8, d);
    out->f[5] = exdb_getFloat(x, D_006DA2D8, d);
    out->f[6] = exdb_getFloat(x, D_006DA2E8, d);
    out->f[7] = exdb_getFloat(x, D_006DA2F8, d);
    out->f[8] = exdb_getFloat(x, D_006DA308, d);
    out->f[9] = exdb_getFloat(x, D_006DA310, d);
    out->f[10] = exdb_getFloat(x, D_006DA320, d);
    out->f[11] = exdb_getFloat(x, D_006DA330, d);
    out->f[12] = exdb_getFloat(x, D_006DA340, d);
    out->f[13] = exdb_getFloat(x, D_006DA350, d);
    out->f[14] = exdb_getFloat(x, D_006DA360, d);
    out->f[15] = exdb_getFloat(x, D_006DA370, d);
    out->f[16] = exdb_getFloat(x, D_006DA380, d);
    out->f[17] = exdb_getFloat(x, D_006DA390, d);
    out->f[18] = exdb_getFloat(x, D_006DA3A0, d);
    out->f[19] = exdb_getFloat(x, D_006DA3B0, d);
    out->f[20] = exdb_getFloat(x, D_006DA3C0, d);
    out->i74 = exdb_getInt(x, D_006DA3D0, 100);
}
