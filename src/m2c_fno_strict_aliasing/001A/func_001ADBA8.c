/* matching device: -fno-strict-aliasing for retail register allocation and instruction order */
extern signed char D_00734960;
extern char D_006AC8D0[], D_00734520[], D_007346E0[];
extern void *D_007349E0;
int func_0018B5E8(void *, int);
void func_00276D7C(void *, const char *, int, int);

void func_001ADBA8(void *a, void *b, char *p) {
    if (!D_00734960) {
        D_00734960 = 1;
        D_007349E0 = D_006AC8D0;
    }
    *(void **)(p+0x66C) = D_00734520;
    *(int *)(p+0x674) = 0;
    p[0x678] = 0;
    p[0x67A] = 0;
    *(void **)(p+0x684) = &D_007349E0;
    func_0018B5E8(p+0x690, 3);
    func_00276D7C(*(void **)(p+0xAF8), D_007346E0, 0, 0);
}
