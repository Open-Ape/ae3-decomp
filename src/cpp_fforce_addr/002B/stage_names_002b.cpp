/* matching device: -fforce-addr keeps each address in a register, as the table copies need. */
#include "common.h"

/* matching device: the array form with an initializer list builds each row on the stack and copies it to the table. */
inline void *operator new[](__SIZE_TYPE__, void *p) { return p; }

/* A 32-byte name, copied from its constant as two quadwords. */
struct Name {
    s128 lo, hi;
    Name() {}
    Name(const char *text)
    {
        lo = ((const s128 *)text)[0];
        hi = ((const s128 *)text)[1];
    }
};
/* The menu code indexes this table by stage number and reads the first name. */
struct Stage { Name name, alternate; };
struct State { void (*update)(); bool init, flag; };

extern "C" {
extern State D_006926F0;
extern Stage D_0073FF50[28];
void func_0038BE04(State *);
void func_0038BE18(State *);
/* "seaside", "woods", "castle", "boss1" and so on up to "specter2" and "round2". */
extern const char D_006F7BE0[], D_006F7C00[], D_006F7C20[], D_006F7C40[];
extern const char D_006F7C60[], D_006F7C80[], D_006F7CA0[], D_006F7CC0[];
extern const char D_006F7CE0[], D_006F7D00[], D_006F7D20[], D_006F7D40[];
extern const char D_006F7D60[], D_006F7D80[], D_006F7DA0[], D_006F7DC0[];
extern const char D_006F7DE0[], D_006F7E00[], D_006F7E20[], D_006F7E40[];
extern const char D_006F7E60[], D_006F7E80[], D_006F7EA0[], D_006F7EC0[];
extern const char D_006F7EE0[], D_006F7F00[], D_006F7F20[], D_006F7F40[];
extern const char D_006F7F60[], D_006F7F80[], D_006F7FA0[], D_006F7FC0[];
extern const char D_006F7FE0[], D_006F8000[], D_006F8020[], D_006F8040[];
extern const char D_006F8060[], D_006F8080[], D_006F80A0[], D_006F80C0[];
extern const char D_006F80E0[], D_006F8100[], D_006F8120[], D_006F8140[];
extern const char D_006F8160[], D_006F8180[], D_006F81A0[], D_006F81C0[];
extern const char D_006F81E0[], D_006F8200[], D_006F8220[], D_006F8240[];
extern const char D_006F8260[], D_006F8280[], D_006F82A0[], D_006F82C0[];
}

/* Static construction and destruction of the menu state and the stage name table. */
extern "C" void func_002B98D0(s32 init, s32 priority)
{
    s32 other = priority ^ 0xFFFF;
    s32 first = init ^ 1;
    if ((other | first) == 0)
        func_0038BE04(&D_006926F0);
    /* matching device: the second test starts the count of table instructions again for the first optimization pass. */
    if ((other | first) == 0) {
        new (D_0073FF50) Stage[28] = {
            { Name(D_006F7BE0), Name(D_006F7C00) },
            { Name(D_006F7C20), Name(D_006F7C40) },
            { Name(D_006F7C60), Name(D_006F7C80) },
            { Name(D_006F7CA0), Name(D_006F7CC0) },
            { Name(D_006F7CE0), Name(D_006F7D00) },
            { Name(D_006F7D20), Name(D_006F7D40) },
            { Name(D_006F7D60), Name(D_006F7D80) },
            { Name(D_006F7DA0), Name(D_006F7DC0) },
            { Name(D_006F7DE0), Name(D_006F7E00) },
            { Name(D_006F7E20), Name(D_006F7E40) },
            { Name(D_006F7E60), Name(D_006F7E80) },
            { Name(D_006F7EA0), Name(D_006F7EC0) },
            { Name(D_006F7EE0), Name(D_006F7F00) },
            { Name(D_006F7F20), Name(D_006F7F40) },
            { Name(D_006F7F60), Name(D_006F7F80) },
            { Name(D_006F7FA0), Name(D_006F7FC0) },
            { Name(D_006F7FE0), Name(D_006F8000) },
            { Name(D_006F8020), Name(D_006F8040) },
            { Name(D_006F8060), Name(D_006F8080) },
            { Name(D_006F80A0), Name(D_006F80C0) },
            { Name(D_006F80E0), Name(D_006F8100) },
            { Name(D_006F8120), Name(D_006F8140) },
            { Name(D_006F8160), Name(D_006F8180) },
            { Name(D_006F81A0), Name(D_006F81C0) },
            { Name(D_006F81E0), Name(D_006F8200) },
            { Name(D_006F8220), Name(D_006F8240) },
            { Name(D_006F8260), Name(D_006F8280) },
            { Name(D_006F82A0), Name(D_006F82C0) }
        };
    }
    if (((priority ^ 0xFFFF) | init) == 0)
        func_0038BE18(&D_006926F0);
}
