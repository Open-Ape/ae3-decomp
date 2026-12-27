extern "C" {
extern char WaterNet_vtable[];
void Gadget_destruct_base(void *) throw();
extern int D_00697220;
}
struct Base {
    void *table;
    ~Base() { Gadget_destruct_base(this); }
};
struct Object : Base {

    ~Object() {
        table = WaterNet_vtable;
        D_00697220 = 0;
    }
};
/* Destroys the water net and forgets the pointer to it. */
extern "C" void WaterNet_destruct(Object *p) { p->~Object(); }
