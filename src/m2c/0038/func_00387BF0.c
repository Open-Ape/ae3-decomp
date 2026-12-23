void *_Znwj(unsigned);
int func_002B981C(void);
void ScreenLauncherEntity_construct(void *, int, int, int, int, int);

void *func_00387BF0(int a, int b, int c) {
    void *p = _Znwj(0x120);
    ScreenLauncherEntity_construct(p, a, b, func_002B981C(), 0, c);
    return p;
}
