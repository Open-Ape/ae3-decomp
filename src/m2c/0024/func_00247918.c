/* Inferred debug text primitive layout from the stores before the draw-list update. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef struct {
    void *vt;
    u8 a, b, c;
    u8 pad[9];
    s128 position;
    char *text;
    s32 capacity, id;
    u8 reserved[4];
    char bytes[];
} Prim;

extern Prim *D_00649394;
extern u8 D_006AF0D8[];
typedef struct Opt Opt;
void func_00248674(const Opt *, Prim *);
u32 strlen(const char *);
char *strcpy(char *, const char *);

void func_00247918(const Opt **opt, s128 v, const char *buf, s32 id)
{
    Prim *p = D_00649394;
    Prim *out;
    if (p) {
        p->a = 1;
        p->b = 1;
        p->c = 0;
        p->vt = D_006AF0D8;
        /* matching device: pack the homogeneous coordinate while retaining the first three lanes. */
        p->position = m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v)), v);
        p->id = id;
        p->capacity = (strlen(buf) + 16) & ~15;
        char *dst = p->bytes;
        p->text = dst;
        strcpy(dst, buf);
        out = p;
    } else {
        out = 0;
    }
    func_00248674(*opt, out);
}
