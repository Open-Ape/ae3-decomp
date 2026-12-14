extern "C" {
extern char D_006B3238[];
void func_00332734(void *) throw();
extern int D_00697220;
}
struct Base {
    void *table;
    ~Base() { func_00332734(this); }
};
struct Object : Base {

    ~Object() {
        table = D_006B3238;
        D_00697220 = 0;
    }
};
extern "C" void func_005A1098(Object *p) { p->~Object(); }
