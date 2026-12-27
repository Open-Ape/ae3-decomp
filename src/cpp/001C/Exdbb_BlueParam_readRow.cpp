#include "common.h"

struct Name { u128 a, b; };
struct Params1C0C6C {
    Name names[1];
    f32 values[38];
    s32 flags[2];
};

extern "C" {
Name Octaword_fromText(const char *s) throw();
Name exdb_getName(char *x, const char *s, Name def) throw();
f32 exdb_getFloat(u8 *self, const char *name, f32 def) throw();
s32 exdb_getInt(u8 *self, const char *name, s32 def) throw();
extern char D_006D6F78[];
extern char D_006D6F80[];
extern char D_006D6F88[];
extern char D_006D6F98[];
extern char D_006D6FA8[];
extern char D_006D6FB8[];
extern char D_006D6FC8[];
extern char D_006D6FD8[];
extern char D_006D6FE8[];
extern char D_006D6FF8[];
extern char D_006D7000[];
extern char D_006D7008[];
extern char D_006D7010[];
extern char D_006D7020[];
extern char D_006D7030[];
extern char D_006D7040[];
extern char D_006D7050[];
extern char D_006D7060[];
extern char D_006D7070[];
extern char D_006D7080[];
extern char D_006D7090[];
extern char D_006D70A0[];
extern char D_006D70B0[];
extern char D_006D70C0[];
extern char D_006D70D0[];
extern char D_006D70E0[];
extern char D_006D70F0[];
extern char D_006D7100[];
extern char D_006D7110[];
extern char D_006D7120[];
extern char D_006D7138[];
extern char D_006D7150[];
extern char D_006D7160[];
extern char D_006D7178[];
extern char D_006D7190[];
extern char D_006D71A0[];
extern char D_006D71B0[];
extern char D_006D71C0[];
extern char D_006D71D8[];
extern char D_006D71F0[];
extern char D_006D7208[];
extern char D_006D7218[];
}

/* Fills one row from the file by column names, with defaults for missing cells: the name and 38 decimal and 2 whole
 * numbers, such as blueHPMax, duelTime and EnemyMax. */
extern "C" void Exdbb_BlueParam_readRow(void *self, Params1C0C6C *out, u8 *x)
{
    out->names[0] = exdb_getName((char *)x, D_006D6F80, Octaword_fromText(D_006D6F78));
    out->values[0] = exdb_getFloat(x, D_006D6F88, 0.8f);
    out->values[1] = exdb_getFloat(x, D_006D6F98, 2.0f);
    out->values[2] = exdb_getFloat(x, D_006D6FA8, 100.0f);
    out->values[3] = exdb_getFloat(x, D_006D6FB8, 2.0f);
    out->values[4] = exdb_getFloat(x, D_006D6FC8, 400.0f);
    out->values[5] = exdb_getFloat(x, D_006D6FD8, 2.5f);
    out->values[6] = exdb_getFloat(x, D_006D6FE8, 5.0f);
    out->values[7] = exdb_getFloat(x, D_006D6FF8, 0.8f);
    out->values[8] = exdb_getFloat(x, D_006D7000, 0.5f);
    out->values[9] = exdb_getFloat(x, D_006D7008, 0.2f);
    out->values[10] = exdb_getFloat(x, D_006D7010, 4.0f);
    out->values[11] = exdb_getFloat(x, D_006D7020, 3.0f);
    out->values[12] = exdb_getFloat(x, D_006D7030, 2.5f);
    out->values[13] = exdb_getFloat(x, D_006D7040, 30.0f);
    out->values[14] = exdb_getFloat(x, D_006D7050, 30.0f);
    out->values[15] = exdb_getFloat(x, D_006D7060, 0.5f);
    out->values[16] = exdb_getFloat(x, D_006D7070, 1.0f);
    out->values[17] = exdb_getFloat(x, D_006D7080, 0.15f);
    out->values[18] = exdb_getFloat(x, D_006D7090, 0.125f);
    out->values[19] = exdb_getFloat(x, D_006D70A0, 0.1f);
    out->values[20] = exdb_getFloat(x, D_006D70B0, 2.0f);
    out->values[21] = exdb_getFloat(x, D_006D70C0, 180.0f);
    out->values[22] = exdb_getFloat(x, D_006D70D0, 80.0f);
    out->values[23] = exdb_getFloat(x, D_006D70E0, 120.0f);
    out->values[24] = exdb_getFloat(x, D_006D70F0, 20.0f);
    out->values[25] = exdb_getFloat(x, D_006D7100, 4.0f);
    out->values[26] = exdb_getFloat(x, D_006D7110, 0.5f);
    out->values[27] = exdb_getFloat(x, D_006D7120, 400.0f);
    out->values[28] = exdb_getFloat(x, D_006D7138, 50.0f);
    out->values[29] = exdb_getFloat(x, D_006D7150, 0.5f);
    out->values[30] = exdb_getFloat(x, D_006D7160, 0.1f);
    out->values[31] = exdb_getFloat(x, D_006D7178, 25.0f);
    out->values[32] = exdb_getFloat(x, D_006D7190, 500.0f);
    out->values[33] = exdb_getFloat(x, D_006D71A0, 80.0f);
    out->values[34] = exdb_getFloat(x, D_006D71B0, 50.0f);
    out->values[35] = exdb_getFloat(x, D_006D71C0, 0.3f);
    out->values[36] = exdb_getFloat(x, D_006D71D8, 2.5f);
    out->values[37] = exdb_getFloat(x, D_006D71F0, 120.0f);
    out->flags[0] = exdb_getInt(x, D_006D7208, 5);
    out->flags[1] = exdb_getInt(x, D_006D7218, 9);
}
