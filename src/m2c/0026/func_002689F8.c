void *_Znwj(unsigned);
void func_002858B0(void *, int);

void *func_002689F8(char *self) {
    void *p = *(void **)(self + 0x100);
    if (p) return p;
    int *created = _Znwj(4);
    func_002858B0(created, *(int *)(self + 0xFC));
    *(void **)(self + 0x100) = created;
    return created;
}
