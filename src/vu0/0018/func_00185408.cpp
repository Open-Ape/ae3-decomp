typedef float Vec __attribute__((vector_size(16)));
struct Point { Vec position, delta; };
struct Basis { Vec x, y, z; };

extern "C" void func_00185408(Point *p, const Basis *m) {
    for (int i = 11; i >= 0; --i, ++p) {
        Vec v = p->position;
        Vec t, out;
        t = __builtin_mips5900_vmulbc(15, m->x, v, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, m->y, v, 2, t);
        out = __builtin_mips5900_vmaddbc(15, t, m->z, v, 4, out);
        out = __builtin_mips5900_vsub(15, out, v, out);
        p->delta = __builtin_mips5900_vadd(15, p->delta, out, p->delta);
    }
}
