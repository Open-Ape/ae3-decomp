typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* Moves the sound to a point of the stage; called when the object that makes it has moved. */
void SoundEffect_setPosition(unsigned char *p, v4sf a)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(a));
    u = __builtin_mips5900_prot3w(u);
    *(v2di *)(p + 0x10) = __builtin_mips5900_pcpyld((v2di)u, (v2di)a);
}
