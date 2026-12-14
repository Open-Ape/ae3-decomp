extern void **D_00649728;
void func_00517A90(void *);
void _ZdlPv(void *);

void func_0026EEF4(void) {
    void *p = D_00649728[14];
    if (p) {
        func_00517A90(p);
        _ZdlPv(p);
    }
    D_00649728[14] = 0;
}
