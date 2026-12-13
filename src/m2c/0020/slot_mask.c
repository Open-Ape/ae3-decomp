static __inline__ __attribute__((always_inline)) void build_mask(unsigned *mask, int a, int b, int c, int d, int e, int f, int g, int h) {
    *mask = ((1u << a) | (1u << b) | (1u << c) | (1u << d) |
             (1u << e) | (1u << f) | (1u << g) | (1u << h)) & ~1u;
}

void func_0020ADC0(unsigned *mask, int a, int b, int c, int d, int e, int f, int g, int h) {
    build_mask(mask, a, b, c, d, e, f, g, h);
}

void func_0020AE18(unsigned *mask, int a, int b, int c, int d, int e, int f, int g, int h) {
    build_mask(mask, a, b, c, d, e, f, g, h);
}
