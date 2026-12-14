extern "C" {
extern char D_006B30B0[];
extern int D_00697214;
void func_00338A04(void *, int) throw();
void func_00165220(void *) throw();
void func_00332734(void *) throw();
}
struct Base {
    void *table;
    ~Base() { func_00332734(this); }
};
struct Object : Base {
    char pad[0x80 - sizeof(Base)];
    void *item;
    int a,b,c;
    ~Object() {
        table = D_006B30B0;
        if (item) {
            func_00338A04(item, 0);
            item = 0;
        }
        func_00165220(&c);
        func_00165220(&b);
        func_00165220(&c);
        D_00697214 = 0;
    }
};
extern "C" void func_0059FBBC(Object *obj) { obj->~Object(); }
