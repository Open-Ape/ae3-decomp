typedef float v4sf __attribute__((vector_size(16)));

extern float PlayerBody_getLeftLength(void *p);
extern v4sf PlayerBody_getLeftDirection(void *p);
extern void VectorTween_push(void *p, v4sf v, float f);

void PlayerBody_accelerate(unsigned char *a0, float scale, float f)
{
    v4sf v;

    scale *= PlayerBody_getLeftLength(a0);
    v = PlayerBody_getLeftDirection(a0);
    VectorTween_push(a0 + 0x200, __builtin_mips5900_vmulf(15, v, scale, v), f);
    /* matching device: keep the last call from becoming a tail jump. */
    asm("");
}
