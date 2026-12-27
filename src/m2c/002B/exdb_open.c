#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
} State_002BB03C;

extern State_002BB03C D_007406A8;
extern s32 ExdbReader_clear(State_002BB03C *s);
extern s32 ExdbReader_splitLines(State_002BB03C *s);
extern s32 ExdbReader_readHeader(State_002BB03C *s);
extern void ExdbReader_indexRows(State_002BB03C *s);

/* Opens an exdb file that lies in memory: reads its description, so that rows and cells can be asked for; only one can
 * be open at a time. */
void exdb_open(s32 a, s32 c) {
    D_007406A8.a = a;
    D_007406A8.c = c;
    ExdbReader_clear(&D_007406A8);
    ExdbReader_splitLines(&D_007406A8);
    ExdbReader_readHeader(&D_007406A8);
    ExdbReader_indexRows(&D_007406A8);
}
