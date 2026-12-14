int func_0037052C(int);
int func_003704E8(int);
void func_001F0268(int);
void func_0038CA9C(void *);

void func_002580AC(char *obj) {
    if (func_0037052C(*(int *)(obj + 0x80)) & 0xFF)
        func_001F0268(func_003704E8(*(int *)(obj + 0x80)));
    func_0038CA9C(obj + 0x30);
}
