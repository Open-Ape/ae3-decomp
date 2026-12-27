/* matching device: -fforce-addr preserves the camera argument setup order */
#include "common.h"

// Camera (view) matrix looking from eye towards target, through sceVu0CameraMatrix(m, eye, direction, up).

typedef float v4sf __attribute__((vector_size(16)));

struct Matrix {
    v4sf r[4];
};

extern "C" void sceVu0CameraMatrix(Matrix *m, v4sf *eye, v4sf *dir, v4sf *up);

/* Returns the view matrix of a camera at the first point that looks at the second one, with the given upward direction. */
extern "C" Matrix Matrix_makeView(v4sf eye, v4sf target, v4sf up)
{
    Matrix m;
    v4sf dir;
    dir = __builtin_mips5900_vsub(15, target, eye, dir);
    sceVu0CameraMatrix(&m, &eye, &dir, &up);
    return m;
}
