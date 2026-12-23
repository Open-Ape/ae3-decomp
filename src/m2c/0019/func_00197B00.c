extern void Octaword_fromText(void *, void *);
extern void func_00276F68(int, void *, int, int);
extern signed char D_007331C0, D_007331C8, D_007331D0;
extern char D_007331E0[], D_00733200[], D_00733220[];
extern char D_006D2290[], D_006D22A0[], D_006D22B0[];

void func_00197B00(int **p, int b, int c, unsigned char x, unsigned char y) {
    if (!x) goto second;
    if (y) {
        if (!D_007331C0) {
            Octaword_fromText(D_007331E0, D_006D2290);
            D_007331C0 = 1;
        }
        func_00276F68(p[1][9], D_007331E0, 0, 1);
        return;
    }
fallback:
    if (!x) {
        if (!D_007331D0) {
            Octaword_fromText(D_00733220, D_006D22A0);
            D_007331D0 = 1;
        }
        func_00276F68(p[1][9], D_00733220, 0, 1);
    }
    return;
second:
    if (!y) goto fallback;
    {
        if (!D_007331C8) {
            Octaword_fromText(D_00733200, D_006D22B0);
            D_007331C8 = 1;
        }
        func_00276F68(p[1][9], D_00733200, 0, 1);
        return;
    }
}
