// func_001EE974: construction and destruction of the global vector at 0x0063F980.
extern "C" void func_004CEF88(int, int);

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw() {} };

struct Vector {
    int *start, *finish, *end;
    Vector(const Alloc &a = Alloc()) : start(0), finish(0), end(0) {}
    ~Vector() { func_004CEF88((int)start, end - start); }
};

extern Vector D_0063F980;
inline void *operator new(unsigned int, void *p) { return p; }

extern "C" void func_001EE974(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        new (&D_0063F980) Vector();
    }
    if (((priority ^ 65535) | init) == 0) {
        D_0063F980.~Vector();
    }
}
