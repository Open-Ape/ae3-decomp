// Reconstructed container operation with placeholder class and field names.
typedef unsigned int size_t;
struct Elem { char bytes[16]; };
extern "C" {
void func_004ED104(Elem *a, Elem *b, int c) throw();
void func_004ED0E4(Elem *p, size_t n) throw();
}
struct OB {
    char pad[4];
    Elem *_M_start;
    Elem *_M_finish;
    Elem *_M_end_of_storage;
    void _M_deallocate(Elem *__p, size_t __n) { func_004ED0E4(__p, __n); }
    ~OB() { _M_deallocate(_M_start, _M_end_of_storage - _M_start); }
};
struct O : OB {
    ~O() { func_004ED104(_M_start, _M_finish, 0); }
};
void func_004ED104(Elem *a, Elem *b, int c) throw();
void func_004ED0E4(Elem *p, size_t n) throw();



extern "C" void func_004ECF60(O *o) { o->~O(); }
