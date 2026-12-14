void *_Znwj(unsigned);
void func_005E4FB4(void *, void *);
void func_005E5040(void *, void *);
void func_005E5050(void *);

void func_00378C50(void **self) {
    char a[16], b[16];
    char *p = _Znwj(16);
    func_005E4FB4(p, a);
    func_005E5040(p+4, b);
    func_005E5050(b);
    *self = p;
}
