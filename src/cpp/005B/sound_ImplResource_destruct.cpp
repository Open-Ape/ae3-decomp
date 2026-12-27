// sound_ImplResource_destruct: destructor of a class holding five COW std::strings (inline ~string: string_Rep_M_dispose =
// _Rep::_M_dispose, allocator_destruct_Char = ~allocator, allocator_destruct_base_Char = ~_Alloc_hider), an owned sub-object at 0x50
// (three out-of-line ~string = string_destruct) and an owned object at 0x10. operator_delete = operator delete.
struct __attribute__((aligned(16))) Alloc {
    Alloc() throw() {}
    ~Alloc() throw();
};
struct Rep;
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(void *a) throw();
extern "C" void string_destruct(void *s) throw();
extern "C" void operator_delete(void *p) throw();
extern "C" void SoundHdLoader_freeData(void *p) throw();
extern "C" void ExdbSeDesc_destruct(void *p) throw();
extern "C" void vab_clearSlot(void *p) throw();
extern "C" void MemoryManager_free(void *p) throw();
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }
inline void operator delete(void *p) throw() { operator_delete(p); }

struct Hider {
    char *p;
    ~Hider() { allocator_destruct_base_Char(this); }
};
struct Str {
    Hider h;
    Rep *rep() const { return (Rep *)(h.p - 12); }
    ~Str() { string_Rep_M_dispose(rep(), Alloc()); }
};
struct OStr {
    char *p;
    ~OStr() { string_destruct(this); }
};
struct Sub {
    OStr a, b, c;
    ~Sub() { SoundHdLoader_freeData(this); }
};
struct Other {
    ~Other() { ExdbSeDesc_destruct(this); }
};

struct ImplResource {
    Str s0;
    void *p4;
    Str s8;
    Str sC;
    Other *p10;
    int pad14;
    void *p18;
    unsigned char b1C;
    char pad1D[0x48 - 0x1D];
    Str s48;
    Str s4C;
    Sub *p50;
    ~ImplResource();
};

ImplResource::~ImplResource()
{
    if (p50) {
        delete p50;
        p50 = 0;
    }
    vab_clearSlot(p4);
    if (b1C) {
        MemoryManager_free(p18);
        p18 = 0;
    }
    delete p10;
}
