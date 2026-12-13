typedef float Matrix[4][4] __attribute__((aligned(16)));
extern void func_003BD318(Matrix out);
extern void func_003BD690(Matrix out, Matrix left, Matrix right);
extern float cosf(float angle);
extern float sinf(float angle);

/* Rotate around X. */
void func_003BD6D8(Matrix out, Matrix in, float angle)
{
    Matrix rotation;
    func_003BD318(rotation);
    rotation[1][1] = cosf(angle);
    rotation[1][2] = -sinf(angle);
    rotation[2][1] = sinf(angle);
    rotation[2][2] = cosf(angle);
    func_003BD690(out, rotation, in);
}

/* Rotate around Y. */
void func_003BD760(Matrix out, Matrix in, float angle)
{
    Matrix rotation;
    func_003BD318(rotation);
    rotation[0][0] = cosf(angle);
    rotation[2][0] = sinf(angle);
    rotation[0][2] = -sinf(angle);
    rotation[2][2] = cosf(angle);
    func_003BD690(out, rotation, in);
}

/* Rotate around Z. */
void func_003BD7E8(Matrix out, Matrix in, float angle)
{
    Matrix rotation;
    func_003BD318(rotation);
    rotation[0][0] = cosf(angle);
    rotation[0][1] = -sinf(angle);
    rotation[1][0] = sinf(angle);
    rotation[1][1] = cosf(angle);
    func_003BD690(out, rotation, in);
}
