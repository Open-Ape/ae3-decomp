extern unsigned func_00162124(void *);

#define QUERY_HIGH_BIT(name) \
unsigned name(void *object) { \
    register unsigned mask asm("$15") = func_00162124(object) & 0x8000; \
    __asm__("" : "+r"(mask)); \
    return mask ? 0x8000 : 0; \
}

QUERY_HIGH_BIT(func_00169DD0)
QUERY_HIGH_BIT(func_0016B4BC)
QUERY_HIGH_BIT(func_0016CD04)
