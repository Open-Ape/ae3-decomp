typedef void *(*Query)(void *);
extern signed char D_0072D568;
extern char D_007728E0[], D_0071BCC0[];
extern void Octaword_fromText(void *, const char *);
extern void func_00276F68(void *, void *, int, int);

void func_00606638(Query ***slot)
{
    if (*slot) {
        if (!D_0072D568) {
            Octaword_fromText(D_007728E0, D_0071BCC0);
            D_0072D568 = 1;
        }
        register Query **object __asm__("t7") = *slot;
        register Query **receiver __asm__("a0") = object;
        func_00276F68((*object)[11](receiver), D_007728E0, 0, 0);
        *slot = 0;
    }
}
