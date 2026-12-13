// Destroy the three-pointer vector member using its element-specific helpers.
typedef unsigned int size_t;
extern "C" {
void func_0051B638(void **a, void **b, int c) throw();
void func_0051CD30(void **p, size_t n) throw();
}
struct OB {
    char pad[4];
    void **_M_start;
    void **_M_finish;
    void **_M_end_of_storage;
    void _M_deallocate(void **__p, size_t __n) { func_0051CD30(__p, __n); }
    ~OB() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }
};
struct O : OB {
    ~O() { func_0051B638(_M_start, _M_finish, 0); }
};
void func_0051B638(void **a, void **b, int c) throw();
void func_0051CD30(void **p, size_t n) throw();



extern "C" void func_0027EE78(O *o) { o->~O(); }
