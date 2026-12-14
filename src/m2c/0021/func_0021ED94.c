extern void *D_00647B80[];
void func_0021D43C(void *);
void _ZdlPv(void *);

void func_0021ED94(void) {
    int i;
    for (i = 0; i < 3; ++i) {
        void *p = D_00647B80[i];
        if (p) {
            func_0021D43C(p);
            _ZdlPv(p);
        }
        D_00647B80[i] = 0;
    }
}
