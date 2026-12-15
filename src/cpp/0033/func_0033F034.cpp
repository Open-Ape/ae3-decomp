extern "C" {
extern char D_006B37E0[];
void func_00342468(void *) throw();
void _ZdlPv(void *) throw();
}
struct Base {
    void *table;

};
struct Object : Base {
    char pad[64 - sizeof(Base)];
    void *member;
    void ***other;
    ~Object() {
        table = D_006B37E0;
        if (other) ((void (*)(void *))(*other)[1])(other);
        void *p = member;
        if (p) {
            func_00342468(p);
            _ZdlPv(p);
            /* matching device: keep delete inside the destructor */
            asm volatile("");
        }
    }
};
extern "C" void func_0033F034(Object *p) { p->~Object(); }
