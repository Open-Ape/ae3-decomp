extern void func_0015DC24(void *);
extern void _ZdlPv(void *);

static __inline__ __attribute__((always_inline)) void releaseArray(void ***owner) {
    register void **base asm("s1") = *owner;
    if (base) {
        register void **it asm("s0") = base+8;
        while (base != it)
            func_0015DC24(--it);
        _ZdlPv(base);
    }
}

void func_0010DE4C(void ***owner) { releaseArray(owner); }
void func_0010DEAC(void ***owner) { releaseArray(owner); }
