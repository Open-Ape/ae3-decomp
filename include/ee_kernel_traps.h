#ifndef EE_KERNEL_TRAPS_H
#define EE_KERNEL_TRAPS_H

/* The EE syscall ABI uses $3 for the service number and $2 for its result. */
#define TRAP(number, inputs...) \
    register int service __asm__("$3") = (number); \
    register int result __asm__("$2"); \
    __asm__ volatile ("syscall" : "=r"(result), "+r"(service) : inputs : "memory"); \
    return result

#define CALL0(name, symbol, number) \
    int name(void) __asm__(#symbol); \
    int name(void) { TRAP(number); }

#define CALL1(name, symbol, number, type, arg) \
    int name(type arg) __asm__(#symbol); \
    int name(type arg) { \
        register type a0 __asm__("$4") = arg; \
        TRAP(number, "r"(a0)); \
    }

#define CALL2(name, symbol, number, type1, arg1, type2, arg2) \
    int name(type1 arg1, type2 arg2) __asm__(#symbol); \
    int name(type1 arg1, type2 arg2) { \
        register type1 a0 __asm__("$4") = arg1; \
        register type2 a1 __asm__("$5") = arg2; \
        TRAP(number, "r"(a0), "r"(a1)); \
    }

#define VOID_TRAP(number, args...) do { \
    register int service __asm__("$3") = (number); \
    __asm__ volatile ("syscall" : "+r"(service) : args : "$2", "memory"); \
} while (0)

#endif
