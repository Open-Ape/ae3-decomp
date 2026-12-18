/* matching device: -mvu0-use-vf1-vf31 and -fno-strict-aliasing retain the VU loads and matrix copies. */
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u128 a, b; } Name;
typedef struct { s128 row[4]; } Matrix;
typedef struct Object Object;
typedef struct Source Source;
struct Source { void *(**vt)(Source *, s128); };
typedef struct {
    Name name;
    Matrix original;
    Matrix copy;
} Frame;

Matrix *func_0037A1CC(Object *);
void func_0037A7D0(const Name *);
extern s128 D_0071B460;
extern const Name D_0071B470;

/* The third argument is unused. The fourth supplies a full vector to the output. */
void func_005FE56C(void *self, Source *source, s32 unused, s128 value)
{
    Frame frame;
    frame.name = D_0071B470;
    func_0037A7D0(&frame.name);
    void *out = source->vt[2](source, D_0071B460);
    if (out != NULL) {
        Matrix *matrix = func_0037A1CC((Object *)(M2C_FIELD(self, u8 **, 0x14) + 0x660));
        s128 xy, zw;
        /* matching device: keep the zero pair separate from its input until ZW is packed. */
        __asm__("ppacw %0,%1,%1" : "=&r"(xy) : "r"(0));
        s128 x = matrix->row[0];
        frame.original.row[0] = x;
        /* matching device: duplicate the bit pattern of 1.0f for the upper two lanes. */
        __asm__("ppacw %0,%1,%1" : "=r"(zw) : "r"(0x3F800000));
        s128 y = matrix->row[1];
        frame.original.row[1] = y;
        s128 packed = m2c_ee_ppacw_bits(zw, xy);
        Vec direction = (Vec)packed;
        Vec acc = __builtin_mips5900_vmulbc(15, (Vec)x, direction, 1, (Vec)x);
        M2C_FIELD(out, _Bool *, 0) = 1;
        /* matching device: keep the last two matrix reads after the flag store. */
        __asm__ volatile("" ::: "memory");
        s128 z = matrix->row[2];
        frame.original.row[2] = z;
        /* matching device: transfer the packed vector again for the last multiply-add. */
        __asm__("" : "+r"(packed));
        s128 w = matrix->row[3];
        frame.original.row[3] = w;
        acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)y, direction, 2, (Vec)y);
        acc = __builtin_mips5900_vmaddbc(15, acc, (Vec)z, direction, 4, (Vec)z);
        Vec result = __builtin_mips5900_vmaddbc(15, acc, (Vec)w, (Vec)packed, 8, (Vec)w);

        frame.copy.row[0] = x;
        frame.copy.row[1] = y;
        frame.copy.row[2] = z;
        frame.copy.row[3] = w;
        M2C_FIELD(out, s128 *, 0x10) = value;
        M2C_FIELD(out, s128 *, 0x20) = (s128)result;
        M2C_FIELD(out, Matrix *, 0x30) = frame.copy;
    }
}
