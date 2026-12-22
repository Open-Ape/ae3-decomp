extern void **D_00649728;
#ifdef VERSION_SCPS_15096
int sceClose(int);
#else
void func_001DDB60(void *);
#endif
void _ZdlPv(void *);

void func_0026EFF4(void) {
    void *p = D_00649728[15];
    if (p) {
#ifdef VERSION_SCPS_15096
        sceClose(*(int *)((char *)p + 0x18C));
#else
        func_001DDB60(p);
#endif
        _ZdlPv(p);
    }
    D_00649728[15] = 0;
}
