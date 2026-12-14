extern "C" {
extern char D_006AD828[];
void func_004CF474(void *) throw();
void _ZdlPv(void *) throw();
}
struct Base {
    void *table;
    ~Base() {}

};
struct Object : Base {
    char pad[8 - sizeof(Base)];
    void *member;
    ~Object() {
        table = D_006AD828;
        void *p = member;
        if (p) {
            func_004CF474(p);
            _ZdlPv(p);
        }
    }
};
extern "C" void func_001EF380(Object *p) { p->~Object(); }
