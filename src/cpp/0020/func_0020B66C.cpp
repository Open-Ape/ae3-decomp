extern "C" {
extern char D_006ADDE8[];
void func_004DDD64(void *) throw();
void _ZdlPv(void *) throw();
}
struct Base {
    void *table;
    ~Base() {}

};
struct Object : Base {
    char pad[144 - sizeof(Base)];
    void *member;
    ~Object() {
        table = D_006ADDE8;
        void *p = member;
        if (p) {
            func_004DDD64(p);
            _ZdlPv(p);
        }
    }
};
extern "C" void func_0020B66C(Object *p) { p->~Object(); }
