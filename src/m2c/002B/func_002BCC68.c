#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

typedef struct { u8 pad[0x20]; v4si f20; v4si f30; u8 pad40[0x10]; v4si f50; v4si f60; } S;
S *func_002BD32C(s32);

void func_002BCC68(void *self, s32 id) {
    S *s = func_002BD32C(id);
    register f32 zero asm("$14") = 0.0f; /* matching device: register pin */
    register f32 one asm("$13") = 1.0f; /* matching device: register pin */
    register v4si lo asm("$15"); /* matching device: register pin */
    register v4si hi asm("$14"); /* matching device: register pin */
    register v4si z asm("$13"); /* matching device: register pin */
    register v4si w asm("$14"); /* matching device: register pin */
    /* matching device: the four ppacw steps of the (0,0,0,0) and (0,0,0,1) constants as asm with pinned registers */
    __asm__("ppacw %0,%1,%2" : "=r"(lo) : "r"(zero), "r"(zero));
    __asm__("ppacw %0,%1,%2" : "=r"(hi) : "r"(one), "r"(zero));
    __asm__("ppacw %0,%1,%2" : "=r"(z) : "r"(lo), "r"(lo));
    __asm__("ppacw %0,%1,%2" : "=r"(w) : "r"(hi), "r"(lo));
    s->f50 = z;
    s->f30 = w;
    s->f20 = w;
    s->f60 = z;
}
