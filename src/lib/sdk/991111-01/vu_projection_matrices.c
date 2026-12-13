typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];
void identity(Matrix m) __asm__("func_00406248");
void sceVu0MulMatrix(Matrix out, Matrix left, Matrix right);

void sceVu0ViewScreenMatrix(Matrix out, float screen, float aspectX, float aspectY,
                            float centerX, float centerY, float zMin, float zMax,
                            float nearZ, float farZ)
{
    Matrix viewport;
    float offset = (-zMax * nearZ + zMin * farZ) / (-nearZ + farZ);
    float scale = (farZ * nearZ * (-zMin + zMax)) / (-nearZ + farZ);
    identity(out);
    out[0][0] = screen;
    out[1][1] = screen;
    out[2][2] = 0.0f;
    out[3][3] = 0.0f;
    out[3][2] = 1.0f;
    out[2][3] = 1.0f;
    identity(viewport);
    viewport[0][0] = aspectX;
    viewport[1][1] = aspectY;
    viewport[2][2] = scale;
    viewport[3][0] = centerX;
    viewport[3][1] = centerY;
    viewport[3][2] = offset;
    sceVu0MulMatrix(out, viewport, out);
}

void sceVu0DropShadowMatrix(Matrix m, const Vector light, float x, float y, float z, int point)
{
    if (point) {
        float lx = light[0], ly = light[1], lz = light[2];
        float d = 1.0f - (x * lx + y * ly + z * lz);
        m[0][0] = x * lx + d;
        m[1][0] = y * lx;
        m[2][0] = z * lx;
        m[3][0] = -lx;
        m[0][1] = x * ly;
        m[1][1] = y * ly + d;
        m[2][1] = z * ly;
        m[3][1] = -ly;
        m[0][2] = x * lz;
        m[1][2] = y * lz;
        m[2][2] = z * lz + d;
        m[3][2] = -lz;
        m[0][3] = x;
        m[1][3] = y;
        m[2][3] = z;
        m[3][3] = d - 1.0f;
    } else {
        float lx = light[0], ly = light[1], lz = light[2];
        float d = x * lx + y * ly + z * lz;
        float k = -1.0f / d;
        m[0][0] = k * (x * lx - d);
        m[1][0] = k * (y * lx);
        m[2][0] = k * (z * lx);
        m[3][0] = k * -lx;
        m[0][1] = k * (x * ly);
        m[1][1] = k * (y * ly - d);
        m[2][1] = k * (z * ly);
        m[3][1] = k * -ly;
        m[0][2] = k * (x * lz);
        m[1][2] = k * (y * lz);
        m[2][2] = k * (z * lz - d);
        m[3][2] = k * -lz;
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = k * -d;
    }
}
