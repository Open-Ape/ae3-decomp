#include "common.h"

/* matching device: enable VU0 arithmetic on the position and normal. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: default construction preserves the four-vector result layout. */
struct Point {
    Vec value;
    Point() {}
};
struct Result { Point point[4]; };
struct Buffer { u8 *data; u8 pad[12]; };

extern "C" {
void func_0029045C(Buffer *, Vec, s32, s32, s32, f32);
void func_002E6F7C(Result *, Buffer *, Words, Vec);
f32 func_004748AC(Vec, Vec);
}

static inline Vec step(Vec point, Vec normal)
{
    Vec d = __builtin_mips5900_vmulf(15, normal, 0.1f, normal);
    return __builtin_mips5900_vadd(15, point, d, point);
}

extern "C" s32 func_002BB6C8(Words pos, Words dir)
{
    Result result;
    Buffer buffer;
    Vec p = (Vec)pos;
    Vec n = (Vec)dir;
    func_0029045C(&buffer, step(p, n), 0, 4, 0, 1.0f);
    func_002E6F7C(&result, &buffer, dir, step(p, n));
    Vec d = __builtin_mips5900_vsub(15, result.point[0].value, result.point[2].value,
                                    result.point[0].value);
    f32 len = __builtin_sqrtf(func_004748AC(d, d));
    if (len > 3.0f && len < 5.0f) {
        if (buffer.data)
            delete[] buffer.data;
        return 0;
    }
    if (buffer.data)
        delete[] buffer.data;
    return 1;
}
