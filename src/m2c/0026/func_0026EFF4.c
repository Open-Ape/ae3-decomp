extern void **D_00649728;
void func_001DDB60(void *);
void _ZdlPv(void *);

void func_0026EFF4(void) {
    void *p = D_00649728[15];
    if (p) {
        func_001DDB60(p);
        _ZdlPv(p);
    }
    D_00649728[15] = 0;
}
