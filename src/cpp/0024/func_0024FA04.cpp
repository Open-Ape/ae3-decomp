// func_0024FA04: run the file-load queue (std::deque<Task*> at +0x14). With a mode, every queued task is
// run to the end; without, only the front one is stepped and the result is whether the queue is empty.
// A finished task gets its buffer filled (from the archive at +0x10 when it holds the file); a ".sz" file
// is unpacked in place and re-registered without its suffix in the directory map at +0x04.
// In the single-step half each read path steps the task again on its own; the two calls are merged into
// one tail in the output.
#include "common.h"

typedef unsigned int size_t;

extern "C" {
size_t strlen(const char *) throw();
void free(void *) throw();
extern char D_0072BFB4;
}

struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw() {} };
struct Rep { int len; int cap; int ref; };
struct StrBase;
struct String;

extern "C" {
void func_00626D48(Rep *r, const Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(void *s) throw();
void func_0049C148(void *s) throw();
void func_00626FB0(String *d, const StrBase *s) throw();
void func_00627038(String *d, const StrBase *s, size_t pos, size_t n) throw();
size_t func_00627D60(const StrBase *s, const char *p, size_t pos, size_t n) throw();
void func_00627360(StrBase *s, size_t n, char c) throw();
char *func_00626D00(const StrBase *s, size_t pos, size_t n) throw();
StrBase &func_00509B70(StrBase *s, char *i1, char *i2, char *k1, char *k2, s32 tag) throw();
void func_004159F8(const char *) throw();
int func_00627E60(const StrBase *a, const StrBase *b) throw();
const char *func_0024DED4(const StrBase *s) throw();
}

struct Hider : Alloc { char *_M_p; };
struct StrBase {
    Hider _M_dataplus;
    Rep *_M_rep() const { return &((Rep *)_M_dataplus._M_p)[-1]; }
    size_t size() const { return _M_rep()->len; }
    Alloc get_allocator() const { return *(const Alloc *)this; }
    char *_M_data() const { return _M_dataplus._M_p; }
    char *_M_ibegin() const { return _M_dataplus._M_p; }
    const char *c_str() const { _M_data()[size()] = D_0072BFB4; return _M_data(); }
    size_t rfind(const char *s, size_t pos = (size_t)-1) const { return func_00627D60(this, s, pos, strlen(s)); }
    char *_M_check(size_t pos) const
    {
        if (pos > size())
            func_004159F8("basic_string::_M_check");
        return _M_ibegin() + pos;
    }
    char *_M_fold(size_t pos, size_t off) const
    {
        bool testoff = off < size() - pos;
        size_t newoff = testoff ? off : size() - pos;
        return _M_ibegin() + pos + newoff;
    }
    StrBase &replace(char *i1, char *i2, char *k1, char *k2) { return func_00509B70(this, i1, i2, k1, k2, 0); }
    StrBase &erase(size_t pos = 0, size_t n = (size_t)-1) { return replace(_M_check(pos), _M_fold(pos, n), _M_data(), _M_data()); }
    StrBase &erase2(size_t pos = 0, size_t n = (size_t)-1) { return replace(_M_check(pos), func_00626D00(this, pos, n), _M_data(), _M_data()); }
    void resize(size_t n) { func_00627360(this, n, char()); }
};

struct String : StrBase {
    String(const StrBase &o) { func_00626FB0(this, &o); }
    String(const StrBase &o, size_t pos, size_t n = (size_t)-1) { func_00627038(this, &o, pos, n); }
    ~String() throw()
    {
        const Alloc &a = get_allocator();
        func_00626D48(_M_rep(), &a);
        func_00626C70(const_cast<Alloc *>(&a));
        func_00626C68(this);
    }
};

struct NameString : StrBase {
    ~NameString() throw()
    {
        const Alloc &a = get_allocator();
        func_00626D48(_M_rep(), &a);
        func_00626C70(const_cast<Alloc *>(&a));
        func_0049C148(this);
    }
};

inline bool operator<(const StrBase &a, const StrBase &b) { return func_00627E60(&a, &b) < 0; }

struct Allocator {
    virtual void *DoAlloc(int n, const char *name) throw();
    virtual void v1() throw();
    virtual void *Realloc(void *p, int n) throw();
    virtual int Free() throw();
    int count;
    void *Alloc(int n, const char *name) { count++; return DoAlloc(n, name); }
};

struct Info {
    u8 *data;
    int size;
    Allocator *alloc;
    int state;
};

struct Task {
    NameString name;
    s32 pad4[5];
    s32 state;  // 0x18
    s32 pad1C[2];
    s32 size;   // 0x24
    s32 pad28[14];
    Info *info; // 0x60
    ~Task() throw() {}
};

struct Archive;
struct Loader;

extern "C" {
s32 func_0024E260(Task *t, u8 mode) throw();
s32 func_0024E10C(Task *t, u8 *buf, s32 off, s32 n) throw();
s32 func_0024E2E0(Archive *a, const char *name, s32 *where) throw();
s32 func_0024E4C4(Archive *a, s32 h, void *dst, s32 n) throw();
s32 func_00252084(Loader *l) throw();
s32 func_0036CC3C(u8 *p) throw();
void func_0036CC58(u8 *p, s32 a, s32 b) throw();
void func_0036EE38(void) throw();
}

/* std::map<std::string, Info *> */
struct FValue {
    const StrBase first;
    Info *second;
    FValue(const StrBase &k, Info *const &v) { func_00626FB0((String *)&first, &k); second = v; }
    ~FValue() throw();
};
extern "C" void func_0050B274(FValue *v) throw();
inline FValue::~FValue() throw() { func_0050B274(this); }

struct FNodeBase {
    int color;
    FNodeBase *parent;
    FNodeBase *left;
    FNodeBase *right;
};
struct FNode : FNodeBase {
    FValue value;
};

struct FIter {
    FNodeBase *node;
    FIter() {}
    FIter(FNode *n) { node = n; }
    FIter(const FIter &o);
    FValue &operator*() const { return ((FNode *)node)->value; }
};
inline bool operator==(const FIter &a, const FIter &b) { return a.node == b.node; }

extern "C" void func_0050B230(FIter *d, const void *s) throw();
inline FIter::FIter(const FIter &o) { func_0050B230(this, &o); }

struct FLess { bool operator()(const StrBase &a, const StrBase &b) const { return a < b; } };

struct FTree {
    FNode *header;
    size_t count;
    FLess comp;
};

extern "C" {
FIter func_00509D80(FTree *t, const StrBase &k) throw();
FIter func_00509CC8(FTree *t, const StrBase &k) throw();
FIter func_00509E00(FTree *t, FIter pos, const FValue &v) throw();
FNodeBase *func_004C9494(FNodeBase *z, FNodeBase *&root, FNodeBase *&left, FNodeBase *&right) throw();
void func_0050B2C4(FNode *p, size_t n) throw();
Info *&func_0050B2E4(void *m, const StrBase &k) throw();
}

struct FMap {
    FTree t;
    FIter lower_bound(const StrBase &k) { return func_00509D80(&t, k); }
    FIter find(const StrBase &k) { return func_00509CC8(&t, k); }
    FIter end() { return FIter(t.header); }
    FLess key_comp() const { return t.comp; }
    FIter insert(FIter pos, const FValue &v) { return func_00509E00(&t, pos, v); }
    void tree_erase(const FIter &p)
    {
        FIter pos((FNode *)p.node);
        FNode *y = (FNode *)func_004C9494(pos.node, t.header->parent, t.header->left, t.header->right);
        func_0050B274(&y->value);
        free(y);
        --t.count;
    }
    void erase(const FIter &p) { FIter pos((FNode *)p.node); tree_erase(pos); }
    void tree_erase2(const FIter &p)
    {
        FIter pos((FNode *)p.node);
        FNode *y = (FNode *)func_004C9494(pos.node, t.header->parent, t.header->left, t.header->right);
        func_0050B274(&y->value);
        func_0050B2C4(y, 1);
        --t.count;
    }
    void erase2(const FIter &p) { FIter pos((FNode *)p.node); tree_erase2(pos); }
    Info *&operator[](const StrBase &k)
    {
        FIter i = lower_bound(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert(i, FValue(k, (Info *)0));
        return (*i).second;
    }
};

/* std::map<std::string, FMap *> */
struct DNode {
    int color;
    DNode *parent;
    DNode *left;
    DNode *right;
    char *key;
    FMap *second;
};
struct DIter {
    DNode *node;
    DIter() {}
    DIter(const DIter &o) { node = o.node; }
};
struct DTree {
    DNode *header;
    size_t count;
    FLess comp;
};
extern "C" DIter func_00509C10(DTree *t, const StrBase &k) throw();

/* std::deque<Task *> */
struct DqIter {
    Task **_M_cur;
    Task **_M_first;
    Task **_M_last;
    Task ***_M_node;
    Task *&operator*() const { return *_M_cur; }
};
inline bool operator==(const DqIter &x, const DqIter &y) { return x._M_cur == y._M_cur; }
struct Deque;
extern "C" void func_00509F68(Deque *d) throw();
extern "C" void func_0050B3B0(Deque *d) throw();
struct Deque {
    Task ***_M_map;
    size_t _M_map_size;
    DqIter _M_start;
    DqIter _M_finish;
    bool empty() const { return _M_finish == _M_start; }
    Task *&front() { return *_M_start; }
    void pop_front()
    {
        DqIter &s = _M_start;
        if (s._M_cur != s._M_last - 1)
            ++s._M_cur;
        else
            func_00509F68(this);
    }
};

struct Loader {
    s32 pad0;
    DTree dirs;       // 0x04
    Archive *archive; // 0x10
    Deque queue;      // 0x14
};

extern "C" s32 func_0024FA04(Loader *const self, u8 mode)
{
    if (mode) {
        while (!self->queue.empty()) {
            Task *t = self->queue.front();
            func_0024E260(t, 1);
            if (t->state == 2) {
                Info *info = t->info;
                s32 size = t->size;
                info->size = size;
                if (info->alloc->Free() < size)
                    func_00252084(self);
                info->data = (u8 *)info->alloc->Alloc(size, func_0024DED4(&t->name));
                s32 where = -1;
                s32 h = 0;
                if (self->archive)
                    h = func_0024E2E0(self->archive, t->name.c_str(), &where);
                if (where == 0) {
                    func_0024E4C4(self->archive, h, info->data, size);
                    t->state = 4;
                } else {
                    if (where == 1) {
                        s32 n = func_0024E4C4(self->archive, h, info->data, size);
                        func_0024E10C(t, info->data + n, n, size - n);
                    } else {
                        func_0024E10C(t, info->data, 0, size);
                    }
                    func_0024E260(t, 1);
                }
            }
            if (t->state == 4) {
                if (t->name.rfind(".sz") == t->name.size() - 3) {
                    Info *info = t->info;
                    s32 n = func_0036CC3C(info->data);
                    void *p = info->alloc->Realloc(info->data, n);
                    if (!p) {
                        func_00252084(self);
                        p = info->alloc->Realloc(info->data, n);
                        if (!p)
                            func_0036EE38();
                    }
                    info->data = (u8 *)p;
                    func_0036CC58((u8 *)p, info->size, n);
                    info->size = n;
                    String dir(t->name);
                    dir.erase(dir.rfind("/"));
                    FMap *m = func_00509C10(&self->dirs, dir).node->second;
                    String file(t->name, t->name.rfind("/") + 1);
                    FIter it = m->find(file);
                    m->erase(it);
                    file.resize(file.size() - 3);
                    (*m)[file] = info;
                }
                t->info->state = 2;
                delete t;
                self->queue.pop_front();
            }
        }
        return 1;
    }
    if (self->queue.empty())
        return 1;
    Task *t = self->queue.front();
    func_0024E260(t, 0);
    if (t->state == 2) {
        Info *info = t->info;
        s32 size = t->size;
        info->size = size;
        if (info->alloc->Free() < size)
            func_00252084(self);
        info->data = (u8 *)info->alloc->Alloc(size, func_0024DED4(&t->name));
        s32 where = -1;
        s32 h = 0;
        if (self->archive)
            h = func_0024E2E0(self->archive, t->name.c_str(), &where);
        if (where == 0) {
            func_0024E4C4(self->archive, h, info->data, size);
            t->state = 4;
        } else {
            if (where == 1) {
                s32 n = func_0024E4C4(self->archive, h, info->data, size);
                func_0024E10C(t, info->data + n, n, size - n);
                func_0024E260(t, 0);
            } else {
                func_0024E10C(t, info->data, 0, size);
                func_0024E260(t, 0);
            }
        }
    }
    if (t->state == 4) {
        if (t->name.rfind(".sz") == t->name.size() - 3) {
            Info *info = t->info;
            s32 n = func_0036CC3C(info->data);
            void *p = info->alloc->Realloc(info->data, n);
            if (p) {
                info->data = (u8 *)p;
            } else {
                func_00252084(self);
                p = info->alloc->Realloc(info->data, n);
                info->data = (u8 *)p;
            }
            func_0036CC58((u8 *)p, info->size, n);
            info->size = n;
            String dir(t->name);
            dir.erase2(dir.rfind("/"));
            FMap *m = func_00509C10(&self->dirs, dir).node->second;
            String file(t->name, t->name.rfind("/") + 1);
            FIter it = m->find(file);
            m->erase2(it);
            file.resize(file.size() - 3);
            func_0050B2E4(m, file) = info;
        }
        t->info->state = 2;
        delete t;
        func_0050B3B0(&self->queue);
    }
    return self->queue.empty();
}
