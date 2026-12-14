extern "C" void func_002B4490(void *) throw();
extern "C" void func_0038D4FC(void *) throw();

struct Base { ~Base() { func_0038D4FC(this); } };
struct Object : Base { ~Object() { func_002B4490(this); } };

extern "C" void func_00532EA8(Object *obj) { obj->~Object(); }
