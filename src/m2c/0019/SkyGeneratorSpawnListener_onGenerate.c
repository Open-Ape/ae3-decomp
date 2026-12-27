extern void Octaword_fromText(void *, void *);
extern void Puppet_setOptions(int, void *, int, int);
extern signed char D_007331C0, D_007331C8, D_007331D0;
extern char D_007331E0[], D_00733200[], D_00733220[];
extern char D_006D2290[], D_006D22A0[], D_006D22B0[];

/* Chooses a motion for a single, middle or final throw and leaves the current motion unchanged for the first of
 * several throws. */
void SkyGeneratorSpawnListener_onGenerate(int **p, int b, int c, unsigned char x, unsigned char y) {
    if (!x) goto second;
    if (y) {
        if (!D_007331C0) {
            Octaword_fromText(D_007331E0, D_006D2290);
            D_007331C0 = 1;
        }
        Puppet_setOptions(p[1][9], D_007331E0, 0, 1);
        return;
    }
fallback:
    if (!x) {
        if (!D_007331D0) {
            Octaword_fromText(D_00733220, D_006D22A0);
            D_007331D0 = 1;
        }
        Puppet_setOptions(p[1][9], D_00733220, 0, 1);
    }
    return;
second:
    if (!y) goto fallback;
    {
        if (!D_007331C8) {
            Octaword_fromText(D_00733200, D_006D22B0);
            D_007331C8 = 1;
        }
        Puppet_setOptions(p[1][9], D_00733200, 0, 1);
        return;
    }
}
