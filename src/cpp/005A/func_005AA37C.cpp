extern "C" {
extern char D_006B3470[], D_006B1BC0[];
void func_00344EA4(void *, float) throw();
void func_00351358(void *) throw();
}
struct Base {
    void *table;
    ~Base() {
        table = D_006B1BC0;
        func_00351358(this);
    }
};
struct Object : Base {
    char pad[0x1C];
    void *target;
    ~Object() {
        void *p = target;
        table = D_006B3470;
        func_00344EA4(p, 1.5f);
    }
};
extern "C" void func_005AA37C(Object *obj) { obj->~Object(); }
