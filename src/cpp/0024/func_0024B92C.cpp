extern "C" {
extern char D_006AF308[], D_006AF328[];
extern signed char D_0072D3A0;
struct List { void *vtable; int size; };
extern List D_0072D448;
void func_00508448(List *, void *) throw();
void func_00508384(void *) throw();
}
struct Link {
    int value;
    ~Link() { func_00508384(this); }
};
struct Object {
    void *vtable;
    Link link;
    ~Object() {
        vtable = D_006AF308;
        if (!D_0072D3A0) {
            D_0072D448.vtable = D_006AF328;
            D_0072D448.size = 0;
            D_0072D3A0 = 1;
        }
        func_00508448(&D_0072D448, this);
    }
};
extern "C" void func_0024B92C(Object *obj) { obj->~Object(); }
