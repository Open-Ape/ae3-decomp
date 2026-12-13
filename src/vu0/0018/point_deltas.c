typedef float Vec __attribute__((vector_size(16)));
typedef struct { Vec position, delta; } Point;

void func_00184910(Point *p) {
    int i;
    for (i = 2; i >= 0; --i, ++p)
        p->position = __builtin_mips5900_vadd(15, p->position, p->delta, p->position);
}

void func_0018498C(Point *p, Vec delta) {
    int i;
    for (i = 2; i >= 0; --i, ++p)
        p->delta = __builtin_mips5900_vadd(15, p->delta, delta, p->delta);
}

static __inline__ __attribute__((always_inline))
Vec displacement(Vec v, const Vec *basis) {
    /* The tied operand keeps the two ACC steps ordered. Read the point
       before loading the basis, which may overlap the point array. */
    Vec result, consumed;
    __asm__("" : "+j"(v) : : "memory");
    __asm__("vmulax.xyzw ACC,%3,%1x\n\t"
            "vmadday.xyzw ACC,%2,%1y"
            : "=j"(consumed) : "j"(v), "0"(basis[1]), "j"(basis[0]));
    __asm__("vmaddz.xyzw %0,%1,%2z"
            : "=j"(result) : "j"(basis[2]), "j"(v), "j"(consumed));
    return __builtin_mips5900_vsub(15, result, v, result);
}

void func_001849B4(Point *p, const Vec *basis) {
    int i;
    for (i = 2; i >= 0; --i, ++p)
        p->delta = displacement(p->position, basis);
}

void func_00185328(Point *p) {
    int i;
    for (i = 11; i >= 0; --i, ++p)
        p->position = __builtin_mips5900_vadd(15, p->position, p->delta, p->position);
}

void func_001853A4(Point *p, Vec delta) {
    int i;
    for (i = 11; i >= 0; --i, ++p)
        p->delta = __builtin_mips5900_vadd(15, p->delta, delta, p->delta);
}

void func_001853CC(Point *p, const Vec *basis) {
    int i;
    for (i = 11; i >= 0; --i, ++p)
        p->delta = displacement(p->position, basis);
}
