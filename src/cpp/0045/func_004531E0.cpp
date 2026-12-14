extern "C" {
extern char D_006A3C78[];
void func_0020B628(void *) throw();
extern int D_006302D4;
}
struct Base {
    void *table;
    ~Base() { func_0020B628(this); }
};
struct Object : Base {

    ~Object() {
        table = D_006A3C78;
        D_006302D4 = 0;
    }
};
extern "C" void func_004531E0(Object *p) { p->~Object(); }
