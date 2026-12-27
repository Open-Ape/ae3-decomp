static __inline__ __attribute__((always_inline)) void build_mask(unsigned *mask, int a, int b, int c, int d, int e, int f, int g, int h) {
    *mask = ((1u << a) | (1u << b) | (1u << c) | (1u << d) |
             (1u << e) | (1u << f) | (1u << g) | (1u << h)) & ~1u;
}

/* Copy for derived classes: makes a bit mask of up to eight kinds of objects, 0 for no kind; nobody calls it. */
void EntityKinds_constructFromEight_base(unsigned *mask, int a, int b, int c, int d, int e, int f, int g, int h) {
    build_mask(mask, a, b, c, d, e, f, g, h);
}

/* Makes a set of up to eight kinds of objects, one bit each; kind 0 means nothing and is left out. */
void EntityKinds_constructFromEight(unsigned *mask, int a, int b, int c, int d, int e, int f, int g, int h) {
    build_mask(mask, a, b, c, d, e, f, g, h);
}
