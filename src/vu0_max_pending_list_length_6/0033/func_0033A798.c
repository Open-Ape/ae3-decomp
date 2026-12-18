/* matching device: enable VU0 and limit the pending list to six to order the matrix stores. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
typedef struct { v4si x, y, z, w; } Matrix;

void func_00441F40(void *);
const Matrix *func_0033A6D4(void **, s32);
Matrix *func_00359F44(Matrix *, const Matrix *);

Matrix *func_0033A798(Matrix *out, void **object, s32 index)
{
    Matrix m;
    if (*object == 0 || index < 0) {
        /* matching device: vf0 supplies the homogeneous coordinate. */
        register v4sf zero asm("vf0");
        v2di zeros = (v2di)(s128)0;
        func_00441F40(&m);
        v2di w = __builtin_mips5900_pcpyud(zeros, (v2di)__builtin_mips5900_prot3w((v4si)zero));
        v2di y = __builtin_mips5900_pcpyud(w, zeros);
        /* matching device: retain the fourth row through the second row calculation. */
        asm("" : "+r"(w) : "r"(y));
        out->y = (v4si)y;
        /* matching device: store the second row before the rotations. */
        asm("" : "+r"(y) : "m"(out->y));
        v4si x = __builtin_mips5900_prot3w((v4si)y);
        v4si z = __builtin_mips5900_prot3w(x);
        /* matching device: finish rotating before reusing the second row. */
        asm("" : "+r"(y) : "r"(z));
        out->z = z;
        m.y = (v4si)y;
        /* matching device: delay the remaining stores until the local row is written. */
        asm("" : "+r"(w), "+r"(x) : "m"(m.y));
        out->w = (v4si)w;
        out->x = x;
        m.w = (v4si)w;
        m.x = x;
        m.z = z;
    } else {
        const Matrix *source = func_0033A6D4(object, index);
        func_00441F40(&m);
        Matrix *p = func_00359F44(&m, source);
        out->x = p->x;
        /* matching device: finish copying x before fetching y. */
        asm("" : "+r"(p) : "m"(out->x));
        out->y = p->y;
        /* matching device: finish copying y before fetching z. */
        asm("" : "+r"(p) : "m"(out->y));
        out->z = p->z;
        out->w = p->w;
    }
    return out;
}
