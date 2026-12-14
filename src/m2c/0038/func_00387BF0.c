void *_Znwj(unsigned);
int func_002B981C(void);
void func_0061798C(void *, int, int, int, int, int);

void *func_00387BF0(int a, int b, int c) {
    void *p = _Znwj(0x120);
    func_0061798C(p, a, b, func_002B981C(), 0, c);
    return p;
}
