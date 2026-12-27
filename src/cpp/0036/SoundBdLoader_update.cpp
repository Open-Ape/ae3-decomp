#include "common.h"

struct Str { char *p; };
struct String { char *p; } __attribute__((aligned(16)));
struct Alloc { char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };

struct Entry {
    Str s0;
    Str s4;
    s32 base;
    Str sC;
    Str s10;
    void *iop;
    void *x18;
    s32 x1C;
    Str s20;
    s32 pad24;
    s32 wait;
};

struct DIter {
    Entry **cur, **first, **last, ***node;
    DIter() {}
    DIter(const DIter &x) : cur(x.cur), first(x.first), last(x.last), node(x.node) {}
    DIter(Entry **c, Entry **f, Entry **l, Entry ***n) : cur(c), first(f), last(l), node(n) {}
};
struct BdIter;
extern "C" void FileList_construct(BdIter *) throw();
extern "C" void FileList_destruct(BdIter *) throw();
struct BdIter { s32 pad; BdIter() { FileList_construct(this); } ~BdIter() { FileList_destruct(this); } };

extern "C" {
s32 SoundBdLoader_isGroupDone(s32, const char *) throw();
s32 stageFiles_endPreload(void) throw();
s32 fileReader(void) throw();
s32 FileReader_getDefaultAllocator(s32) throw();
s32 FileReader_load(s32, const char *, s32, s32) throw();
s32 FileReader_free(s32, const char *) throw();
s32 FileReader_listDirectory(s32, BdIter *, const char *, const char *) throw();
void FileList_construct(BdIter *) throw();
void FileList_destruct(BdIter *) throw();
void *FileList_findData(BdIter *, const char *) throw();
s32 FileList_findSize(BdIter *, const char *) throw();
void string_constructCopy(void *, void *) throw();
void string_appendCharsN(void *, const char *, s32) throw();
void *string_assign(void *, void *) throw();
void string_concat(void *, void *, void *) throw();
void string_Rep_M_dispose(Rep *, Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(void *) throw();
void string_destruct(void *) throw();
void string_Alloc_hider_destruct(void *) throw();
void operator_delete(void *) throw();
s32 strlen(const char *) throw();
DIter *deque_decrementIterator_SoundBdRequest(DIter *) throw();
void deque_popBackAux_SoundBdRequest(void *) throw();
void *sceSifAllocIopHeap(s32) throw();
void *operator_new(s32) throw();
s32 Sound_construct(void *) throw();
s32 Sound_createState(void *) throw();
s32 Sound_sendToIop(void *, s32, void *, s32) throw();
s32 sg2_transferIopToSpu(void *, s32, s32) throw();
int sg2_getTransferState(s32) throw();
s32 sceSifFreeIopHeap(void *) throw();
extern void *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern s32 D_006981D8;
extern char D_0072BFB4;
extern char D_00715160[];
extern char D_00715168[];
extern char D_00715170[];
extern char D_00715178[];
extern char D_00715180[];
}

struct Mgr {
    Entry ***map;
    s32 map_size;
    DIter start;
    DIter finish;

    s32 state;
    s32 pad2C;
    s32 cnt;
    DIter end() { return DIter(finish.cur, finish.first, finish.last, finish.node); }
};

struct Loader {
    Mgr *mgr;
    s32 off;
    s32 src;
    s32 remain;
    s32 pos;
    s32 sub;
    s32 chunk;
    s32 handle;
    s32 count;
};

static inline u32 buf_size() { return 128; }
static inline s32 diff(const DIter &x, const DIter &y)
{
    return (s32)buf_size() * (x.node - y.node - 1) + (x.cur - x.first) + (y.last - y.cur);
}

static inline Entry *back(Mgr *m)
{
    DIter tmp = m->end();
    deque_decrementIterator_SoundBdRequest(&tmp);
    return *tmp.cur;
}

static inline const char *c_str(Str *s)
{
    s32 n = ((Rep *)s->p - 1)->len;
    s->p[n] = D_0072BFB4;
    return s->p;
}

static inline void destroy(void *s, Alloc *a)
{
    string_Rep_M_dispose((Rep *)((Str *)s)->p - 1, a);
    allocator_destruct_Char(a);
    allocator_destruct_base_Char(s);
}

/* Works on the oldest request for a file with samples: reads it from the disc and copies it to the sound chip's memory
 * in parts of 64 KB. */
extern "C" void SoundBdLoader_update(Loader *self)
{
    SoundBdLoader_isGroupDone(D_006981D8, D_00715160);
    SoundBdLoader_isGroupDone(D_006981D8, D_00715168);
    switch (self->mgr->state) {
    case 0:
        if (diff(self->mgr->finish, self->mgr->start) != 0) {
            self->mgr->state = 1;
        }
        break;
    case 1: {
        DIter it = self->mgr->end();
        if (it.cur == it.first) {
            it.node = it.node - 1;
            it.first = *it.node;
            it.last = it.first + 128;
            it.cur = it.last;
        }
        --it.cur;
        Entry *e = *it.cur;
        if (--e->wait >= 0) {
            break;
        }
        String s10;
        String s20;
        String s30;
        String s40;
        Alloc a;
        Str *bd = &e->sC;
        stageFiles_endPreload();
        s32 r = fileReader();
        string_constructCopy(&s10, &e->s20);
        string_constructCopy(&s20, &s10);
        string_appendCharsN(&s20, D_00715170, strlen(D_00715170));
        string_assign(&e->s10, &s10);
        string_concat(&s40, &s20, &e->s0);
        string_constructCopy(&s30, &s40);
        string_appendCharsN(&s30, D_00715178, strlen(D_00715178));
        string_assign(bd, &s30);
        destroy(&s30, &a);
        destroy(&s40, &a);
        if (FileReader_load(r, c_str(&e->sC), FileReader_getDefaultAllocator(r), 1) == 0) {
            self->mgr->state = 2;
        } else {
            self->mgr->state = 3;
        }
        destroy(&s20, &a);
        destroy(&s10, &a);
        break;
    }
    case 2: {
        Entry *e = back(self->mgr);
        s32 r = fileReader();
        s32 v = FileReader_getDefaultAllocator(r);
        if (FileReader_load(r, c_str(&e->sC), v, 1) != 0) {
            self->mgr->state = 3;
        }
        break;
    }
    case 3: {
        Entry *e = back(self->mgr);
        s32 r = fileReader();
        BdIter bi;
        FileReader_listDirectory(r, &bi, c_str(&e->s10), D_00715180);
        e->x18 = FileList_findData(&bi, c_str(&e->s0));
        e->x1C = FileList_findSize(&bi, c_str(&e->s0));
        self->mgr->state = 4;
        break;
    }
    case 4: {
        Entry *e = back(self->mgr);
        void *v = sceSifAllocIopHeap(0x10000);
        self->src = (s32)e->x18;
        self->off = 0;
        self->remain = e->x1C;
        e->iop = v;
        self->pos = 0;
        self->sub = 0;
        self->count = 0;
        self->mgr->state = 6;
        break;
    }
    case 5: {
        if (++self->mgr->cnt != 1) {
            break;
        }
        {
            Entry *e = back(self->mgr);
            s32 r = fileReader();
            FileReader_free(r, c_str(&e->sC));
        }
        Entry *e = back(self->mgr);
        if (e != 0) {
            Alloc a;
            string_destruct(&e->s20);
            string_destruct(&e->s10);
            string_destruct(&e->sC);
            string_destruct(&e->s4);
            string_Rep_M_dispose((Rep *)e->s0.p - 1, &a);
            allocator_destruct_Char(&a);
            string_Alloc_hider_destruct(e);
            operator_delete(e);
        }
        {
            Mgr *m = self->mgr;
            if (m->finish.cur != m->finish.first) {
                --m->finish.cur;
            } else {
                deque_popBackAux_SoundBdRequest(m);
            }
        }
        self->mgr->state = 0;
        break;
    }
    case 6: {
        Entry *e = back(self->mgr);
        switch (self->sub) {
        case 0: {
            s32 n;
            if (D_006B3EB0 == 0) {
                void *p = operator_new(0x34);
                Sound_construct(p);
                D_006B3EB0 = p;
            }
            if (D_00697F10 == 0) {
                Sound_createState(D_006B3EB0);
            }
            Sound_sendToIop(D_006B3EB0, self->src, e->iop, 0x10000);
            n = self->remain;
            if (n > 0x10000) {
                n = 0x10000;
            }
            self->chunk = n;
            self->handle = sg2_transferIopToSpu(e->iop, e->base + self->off, n);
            self->sub = 1;
            break;
        }
        case 1:
            self->count++;
            if (sg2_getTransferState(self->handle) == 0) {
                self->sub = 2;
            }
            break;
        case 2:
            self->src += self->chunk;
            self->off += self->chunk;
            self->remain -= self->chunk;
            self->pos += self->chunk;
            if (self->remain > 0) {
                self->sub = 0;
            } else {
                sceSifFreeIopHeap(e->iop);
                self->mgr->state = 5;
                self->mgr->cnt = 0;
            }
            break;
        }
        break;
    }
    }
}
