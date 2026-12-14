extern "C" void func_0021D7D8(void *) throw();
extern "C" void func_0021AFB0(void *) throw();

struct Tail {
    int value;
    ~Tail() { func_0021AFB0(this); }
};
struct Object {
    char pad[0x18];
    Tail tail;
    ~Object() { func_0021D7D8(this); }
};

extern "C" void func_0021D43C(Object *p) { p->~Object(); }
