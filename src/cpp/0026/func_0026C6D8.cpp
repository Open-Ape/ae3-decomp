// Destroy the three-pointer vector member using its element-specific helpers.
typedef unsigned int size_t;
extern "C" {
void func_00515E9C(void **a, void **b, int c) throw();
void func_0051624C(void **p, size_t n) throw();
}
struct OB {
    char pad[0];
    void **_M_start;
    void **_M_finish;
    void **_M_end_of_storage;
    void _M_deallocate(void **__p, size_t __n) { func_0051624C(__p, __n); }
    ~OB() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }
};
struct O : OB {
    ~O() { func_00515E9C(_M_start, _M_finish, 0); }
};
void func_00515E9C(void **a, void **b, int c) throw();
void func_0051624C(void **p, size_t n) throw();



extern "C" void func_0026C6D8(O *o) { o->~O(); }
