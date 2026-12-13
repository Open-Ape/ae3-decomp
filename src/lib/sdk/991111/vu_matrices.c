typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];

void copyVector(Vector out, const Vector in) __asm__("func_004061D0");
void scaleVector(Vector out, const Vector in, float scale) __asm__("func_00406188");
void normalize(Vector out, const Vector in) __asm__("func_00405FE0");
void crossProduct(Vector out, const Vector a, const Vector b) __asm__("func_00405F98");
void identity(Matrix m) __asm__("func_00406248");
void transpose(Matrix out, Matrix m) __asm__("func_00406020");
void translate(Matrix out, Matrix m, const Vector v) __asm__("func_004061A0");
void sceVu0InversMatrix(Matrix out, Matrix m);

void sceVu0LightColorMatrix(Matrix m, const Vector first, const Vector second,
                            const Vector third, const Vector ambient)
{
    copyVector(m[0], first);
    copyVector(m[1], second);
    copyVector(m[2], third);
    copyVector(m[3], ambient);
}

void sceVu0NormalLightMatrix(Matrix m, const Vector first, const Vector second, const Vector third)
{
    Vector direction;
    scaleVector(direction, first, -1.0f);
    normalize(m[0], direction);
    scaleVector(direction, second, -1.0f);
    normalize(m[1], direction);
    scaleVector(direction, third, -1.0f);
    normalize(m[2], direction);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    transpose(m, m);
}

void sceVu0CameraMatrix(Matrix out, const Vector position, const Vector forward, const Vector up)
{
    Matrix camera;
    Vector right;
    identity(camera);
    crossProduct(right, up, forward);
    normalize(camera[0], right);
    normalize(camera[2], forward);
    crossProduct(camera[1], camera[2], camera[0]);
    translate(camera, camera, position);
    sceVu0InversMatrix(out, camera);
}
