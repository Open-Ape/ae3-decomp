typedef float Matrix[4][4] __attribute__((aligned(16)));
extern void vu0_setIdentityMatrix(Matrix out);
extern void vu0_multiplyMatrices(Matrix out, Matrix left, Matrix right);
extern float cosf(float angle);
extern float sinf(float angle);

/* Rotates a matrix around the x axis by an angle in radians; the sense is opposite to that of sceVu0RotMatrixX. */
/* Rotate around X. */
void vu0_rotateMatrixX(Matrix out, Matrix in, float angle)
{
    Matrix rotation;
    vu0_setIdentityMatrix(rotation);
    rotation[1][1] = cosf(angle);
    rotation[1][2] = -sinf(angle);
    rotation[2][1] = sinf(angle);
    rotation[2][2] = cosf(angle);
    vu0_multiplyMatrices(out, rotation, in);
}

/* Rotates a matrix around the y axis by an angle in radians. */
/* Rotate around Y. */
void vu0_rotateMatrixY(Matrix out, Matrix in, float angle)
{
    Matrix rotation;
    vu0_setIdentityMatrix(rotation);
    rotation[0][0] = cosf(angle);
    rotation[2][0] = sinf(angle);
    rotation[0][2] = -sinf(angle);
    rotation[2][2] = cosf(angle);
    vu0_multiplyMatrices(out, rotation, in);
}

/* Rotates a matrix around the z axis by an angle in radians; the sense is opposite to that of sceVu0RotMatrixZ. */
/* Rotate around Z. */
void vu0_rotateMatrixZ(Matrix out, Matrix in, float angle)
{
    Matrix rotation;
    vu0_setIdentityMatrix(rotation);
    rotation[0][0] = cosf(angle);
    rotation[0][1] = -sinf(angle);
    rotation[1][0] = sinf(angle);
    rotation[1][1] = cosf(angle);
    vu0_multiplyMatrices(out, rotation, in);
}
