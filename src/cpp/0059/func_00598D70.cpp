extern "C" {
extern char D_006B2CE0[];
void func_00332734(void *) throw();
extern int D_006971E0;
}
struct Base {
    void *table;
    ~Base() { func_00332734(this); }
};
struct Object : Base {

    ~Object() {
        table = D_006B2CE0;
        D_006971E0 = 0;
    }
};
extern "C" void func_00598D70(Object *p) { p->~Object(); }
