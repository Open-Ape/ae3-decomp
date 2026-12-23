#include "game/entity/MGSMetalEntity.h"
#include "game/entity/MGSSnakeEntity.h"

typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

static inline s32 Eq128(u128 a, u128 b)
{
    v4si t = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s32 r;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(t));
    return r;
}

struct Matrix {
    v2di r0, r1, r2;
    v4sf r3;
};
extern const u128 D_006FB450, D_006FCEF0;

/* Builds an identity matrix with row 3 = position + (0, 10, 0, 0) when key equals ref. */
static inline __attribute__((always_inline)) s32 BuildIfKey(const v4sf &position, u128 key, Matrix *out, const u128 &ref)
{
    if (Eq128(key, ref)) {
        /* matching device: volatile asm helpers with register pins for the identity rows (order and registers) */
        v2di c = (v2di)vz;
        register v2di z asm("$13");
        register v2di r3 asm("$14");
        register v2di r1 asm("$13");
        register v2di r0 asm("$12");
        register v2di r2 asm("$15");
        register s32 ret asm("$2"); /* matching device: register pin */
        v4sf up;
        __asm__ __volatile__("por %0,$0,$0" : "=r"(z));
        up = __builtin_mips5900_vsub(0xD, vz, vz, up);
        ret = 1;
        __asm__ __volatile__("" : "+r"(ret)); /* matching device: barrier */
        __asm__ __volatile__("prot3w %0,%1" : "=r"(r3) : "r"(c));
        __asm__ __volatile__("pcpyud %0,%1,%2" : "=r"(r3) : "r"(z), "r"(r3));
        __asm__ __volatile__("pcpyud %0,%1,%2" : "=r"(r1) : "r"(r3), "r"(z));
        out->r3 = (v4sf)r3;
        __asm__ __volatile__("prot3w %0,%1" : "=r"(r0) : "r"(r1));
        out->r1 = r1;
        __asm__ __volatile__("prot3w %0,%1" : "=r"(r2) : "r"(r0));
        out->r0 = r0;
        out->r2 = r2;
        __asm__ __volatile__(""); /* matching device: barrier */
        up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
        up = __builtin_mips5900_vmulf(0xF, up, 10.0f, up);
        __asm__ __volatile__(""); /* matching device: barrier */
        out->r3 = __builtin_mips5900_vadd(0xF, position, up, up);
        return ret;
    }
    return 0;
}

extern "C" s32 MGSMetalEntity_getMatrix(MGSMetalEntity *self, u128 key, Matrix *out)
{
    return BuildIfKey(self->body.position, key, out, D_006FB450);
}

extern "C" s32 MGSSnakeEntity_getMatrix(MGSSnakeEntity *self, u128 key, Matrix *out)
{
    return BuildIfKey(self->place, key, out, D_006FCEF0);
}
