// Splits the name in buf (std::string) on spaces (text_split -> std::vector<std::string>), looks the
// first word up in the map<string, T*> at +0x10 (falls back to the D_007138D8 entry when absent) and
// passes the entry to RemoteCommand_execute with the name. vector::at(0) range checks give the two
// __throw_out_of_range calls. GCC 3.2 libstdc++ shape, placeholder names.
#include "common.h"

extern "C" char D_007138B8[];
extern "C" char D_007138D8[];
extern "C" s32 std_throw_out_of_range(const char *) throw();

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct Str;
extern "C" void string_constructWithCString(Str *a, const char *s, const Alloc &al) throw();
extern "C" void string_constructCopy(Str *a, const Str *b) throw();
extern "C" void string_Rep_M_dispose(Rep *r, const Alloc &a) throw();
extern "C" void allocator_destruct_Char(Alloc *a) throw();
extern "C" void allocator_destruct_base_Char(void *a) throw();

struct Rep { s32 len, cap, ref; void dispose(const Alloc &a) { string_Rep_M_dispose(this, a); } };
struct Hider { char *p; ~Hider() { allocator_destruct_base_Char(this); } };
struct Str {
    Hider h;
    Str(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, a); }
    Str(const Str &o) { string_constructCopy(this, &o); }
    Rep *rep() const { return &((Rep *)h.p)[-1]; }
    ~Str() { Alloc a; rep()->dispose(a); allocator_destruct_Char(&a); }
};

extern "C" void vector_destroyPointers_String(Str *a, Str *b, s32 c) throw();
extern "C" void StringVector_free(Str *a, s32 n) throw();

struct Vec {
    Str *start, *finish, *eos;
    unsigned int size() const { return finish - start; }
    void _M_range_check(unsigned int n) const { if (n >= size()) std_throw_out_of_range(D_007138B8); }
    Str &at(unsigned int n) { _M_range_check(n); return (*this)[n]; }
    Str &operator[](unsigned int n) { return start[n]; }
    ~Vec() { vector_destroyPointers_String(start, finish, 0); StringVector_free(start, eos - start); }
};

extern "C" Vec text_split(Str s, s32 c) throw();

struct Node;
struct Iter {
    Node *node;
    Iter() {}
    Iter(Node *n) { node = n; }
    Iter(const Iter &o) { node = o.node; }
};
inline bool operator==(const Iter &a, const Iter &b) { return a.node == b.node; }
inline bool operator!=(const Iter &a, const Iter &b) { return a.node != b.node; }

struct Map;
extern "C" Iter tree_find_RemoteCommand(Map *m, const Str &k) throw();
extern "C" void *&map_get_RemoteCommand(Map *m, const Str &k) throw();
struct Map {
    Node *header;
    u32 count;
    Iter find(const Str &k) { return tree_find_RemoteCommand(this, k); }
    Iter end() { return Iter(header); }
    void *&operator[](const Str &k) { return map_get_RemoteCommand(this, k); }
};

extern "C" void RemoteCommand_execute(void *p, const Str &s) throw();

struct Obj {
    char pad[0x10];
    Map map;
    s32 pad18;
    char buf[1];
};

extern "C" void RemoteCommandList_runLine(Obj *self)
{
    Map &m = self->map;
    Str name(self->buf);
    Vec v = text_split(name, 0x20);
    if (m.find(v.at(0)) != m.end()) {
        RemoteCommand_execute(m[v.at(0)], name);
    } else {
        void *p = m[Str(D_007138D8)];
        RemoteCommand_execute(p, name);
    }
}
