typedef float Vector[4] __attribute__((aligned(16)));
typedef Vector Matrix[4];

void sceVu0CopyVector(Vector out, const Vector in);
void sceVu0ScaleVector(Vector out, const Vector in, float scale);
void sceVu0Normalize(Vector out, const Vector in);
void sceVu0OuterProduct(Vector out, const Vector a, const Vector b);
void sceVu0UnitMatrix(Matrix m);
void sceVu0TransposeMatrix(Matrix out, Matrix m);
void sceVu0TransMatrix(Matrix out, Matrix m, const Vector v);
void sceVu0InversMatrix(Matrix out, Matrix m);

void sceVu0LightColorMatrix(Matrix m, const Vector first, const Vector second,
                            const Vector third, const Vector ambient)
{
    sceVu0CopyVector(m[0], first);
    sceVu0CopyVector(m[1], second);
    sceVu0CopyVector(m[2], third);
    sceVu0CopyVector(m[3], ambient);
}

void sceVu0NormalLightMatrix(Matrix m, const Vector first, const Vector second, const Vector third)
{
    Vector direction;
    sceVu0ScaleVector(direction, first, -1.0f);
    sceVu0Normalize(m[0], direction);
    sceVu0ScaleVector(direction, second, -1.0f);
    sceVu0Normalize(m[1], direction);
    sceVu0ScaleVector(direction, third, -1.0f);
    sceVu0Normalize(m[2], direction);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}

void sceVu0CameraMatrix(Matrix out, const Vector position, const Vector forward, const Vector up)
{
    Matrix camera;
    Vector right;
    sceVu0UnitMatrix(camera);
    sceVu0OuterProduct(right, up, forward);
    sceVu0Normalize(camera[0], right);
    sceVu0Normalize(camera[2], forward);
    sceVu0OuterProduct(camera[1], camera[2], camera[0]);
    sceVu0TransMatrix(camera, camera, position);
    sceVu0InversMatrix(out, camera);
}
