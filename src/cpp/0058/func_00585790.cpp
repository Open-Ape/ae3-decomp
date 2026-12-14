extern "C" {
extern char D_006B1E90[];
void func_00332734(void *) throw();
extern int D_00697130;
}
struct Base {
    void *table;
    ~Base() { func_00332734(this); }
};
struct Object : Base {

    ~Object() {
        table = D_006B1E90;
        D_00697130 = 0;
    }
};
extern "C" void func_00585790(Object *p) { p->~Object(); }
