extern void Octaword_fromText(void *, void *);
extern void Puppet_setOptions(int, void *, int, int);
extern signed char D_00732FA0, D_00732FA8, D_00732FB0, D_00732FB8;
extern char D_00732FC0[], D_00732FE0[], D_00733000[], D_00733020[];
extern char D_006D1D68[], D_006D1D78[], D_006D1D88[], D_006D1D98[];

/* Chooses the puppet motion for a single throw or the first, middle or last throw of a group. */
void GroundGeneratorSpawnListener_onGenerate(int **p, int b, int c, unsigned char x, unsigned char y) {
    if (!x) goto second;
    if (y) {
        if (!D_00732FA0) {
            Octaword_fromText(D_00732FC0, D_006D1D68);
            D_00732FA0 = 1;
        }
        Puppet_setOptions(p[1][9], D_00732FC0, 0, 1);
        return;
    }
fallback:
    if (x) {
        if (!D_00732FB0) {
            Octaword_fromText(D_00733000, D_006D1D78);
            D_00732FB0 = 1;
        }
        Puppet_setOptions(p[1][9], D_00733000, 0, 1);
        return;
    } else {
        if (!D_00732FB8) {
            Octaword_fromText(D_00733020, D_006D1D88);
            D_00732FB8 = 1;
        }
        Puppet_setOptions(p[1][9], D_00733020, 0, 1);
        return;
    }
second:
    if (!y) goto fallback;
    {
        if (!D_00732FA8) {
            Octaword_fromText(D_00732FE0, D_006D1D98);
            D_00732FA8 = 1;
        }
        Puppet_setOptions(p[1][9], D_00732FE0, 0, 1);
        return;
    }
}
