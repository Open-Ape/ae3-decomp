extern float D_00697004;
#ifdef VERSION_SCPS_15096
extern float D_0069700C;
#endif
void func_0031ADEC(float *out, float z, float x, float y) {
    float scale = D_00697004;
    out[0] = scale * x;
    out[1] = scale * y;
    out[2] = z;
}

void func_0031AE0C(float *out, float z, float x, float y) {
    float scale = D_00697004;
    out[0] = scale * x;
    out[1] = scale * y;
    out[2] = z;
}

void func_0031BD78(float *out, float x, float y) {
    float scale = D_00697004;
#ifdef VERSION_SCPS_15096
    float rate = D_0069700C;
    out[0] = x * scale / rate;
    out[1] = y * scale / rate;
#else
    out[0] = x * scale;
    out[1] = y * scale;
#endif
}

void func_0031BD94(float *out, float x, float y) {
    float scale = D_00697004;
#ifdef VERSION_SCPS_15096
    float rate = D_0069700C;
    out[0] = x * scale / rate;
    out[1] = y * scale / rate;
#else
    out[0] = x * scale;
    out[1] = y * scale;
#endif
}
