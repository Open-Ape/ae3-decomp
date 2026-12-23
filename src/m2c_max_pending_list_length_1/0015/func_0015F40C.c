/* matching device: compile with -Os -G0 --param max-pending-list-length=1 to preserve instruction order and register allocation. */
#include "common.h"

typedef struct N { struct N *h0; struct N *h4; s32 h8; } N;
typedef struct { N *h0; } L;
typedef struct { u8 pad[0xF0]; s32 hF0; s32 hF4; L *hF8; } T;
extern char D_006CD608[];
extern s8 D_006CD610[];
void Octaword_fromText(T *, const char *);
void func_0015E554(void *);
void func_0015EE60(void *);
s32 func_0015FE90(s8 *);
void *_Znwj(u32);
void *malloc(u32);
void *func_0044E280(s32);

void func_0015F40C(T *p, s32 v) {
    u8 tmp[16]; /* matching device: retail reserves 16 unused stack bytes */
    L *l;
    N *n;
    Octaword_fromText(p, D_006CD608);
    func_0015E554((u8 *)p + 0x20);
    func_0015EE60((u8 *)p + 0x40);
    p->hF0 = func_0015FE90(D_006CD610);
    p->hF4 = v;
    l = _Znwj(4);
    n = malloc(12);
    if (n == NULL) {
        n = func_0044E280(12);
    }
    l->h0 = n;
    p->hF8 = l;
    n->h4 = n;
    n->h0 = n;
}
