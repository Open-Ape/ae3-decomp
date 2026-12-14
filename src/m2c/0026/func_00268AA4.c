void *_Znwj(unsigned);
void func_00256290(void *, int);

void *func_00268AA4(char *self) {
    void *p = *(void **)(self + 0x108);
    if (p) return p;
    int *created = _Znwj(4);
    func_00256290(created, *(int *)(self + 0xFC));
    *(void **)(self + 0x108) = created;
    return created;
}
