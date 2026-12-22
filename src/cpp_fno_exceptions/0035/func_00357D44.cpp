/* Remote command queue: takes "cmd:" lines from the received packet, or sends a ping line every 16 frames. */
#include "common.h"

struct Rep {
    u32 len, cap;
    s32 ref;
};

struct Alloc {
    char pad;
    Alloc() {}
} __attribute__((aligned(16)));

struct Str;
struct Obj;

extern "C" {
u32 strlen(const char *s);
void *memcpy(void *d, const void *s, u32 n);
void *memmove(void *d, const void *s, u32 n);
s32 sprintf(char *, const char *, ...);
void _ZSt20__throw_length_errorPKc(const char *msg);
extern const u32 D_0072BFB0;
extern const char D_0072BFB4;
extern const char D_00713838[], D_00713840[], D_00713850[];
extern Rep D_00772900;
void func_00627128(Str *, const char *, const Alloc *);
void func_00626D48(Rep *, const Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(char **);
void func_00626FB0(char **, const Str *);
u32 func_00627C68(const Str *, const char *, u32, u32);
Str &func_0049C0A4(Str *self, char *i1, char *i2, const char *k1, const char *k2);
Str &func_00509B70(Str *, char *, char *, const char *, const char *, s32);
void func_00359470(Obj *, const Str *);
void func_00357C84(Obj *);
}

template <class T> struct less {
    bool operator()(const T &x, const T &y) const { return x < y; }
};

/* The parts of std::string this function uses. */
struct Str {
    char *p;

    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    char *data() const { return p; }

    Str() {
        Alloc a;
        ++D_00772900.ref;
        p = (char *)(&D_00772900 + 1);
        func_00626C70(&a);
    }
    Str(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    ~Str() {
        {
            Alloc a;
            func_00626D48(rep(), &a);
            func_00626C70(&a);
        }
        func_00626C68(&p);
    }
    char *fold(u32 pos, u32 n) const {
        bool in = n < size() - pos;
        u32 len = in ? n : size() - pos;
        return p + pos + len;
    }
    void erase(u32 pos, u32 n) { func_00509B70(this, p + pos, fold(pos, n), data(), data(), 0); }
    u32 find(const Str &s, u32 pos = 0) const { return func_00627C68(this, s.data(), pos, s.size()); }
    Str &assign(const char *s) { return assign(s, strlen(s)); }
    /* matching device: the body is over the compiler's inline limit */
    inline __attribute__((always_inline)) Str &assign(const char *s, u32 n) {
        if (n > D_0072BFB0)
            _ZSt20__throw_length_errorPKc(D_00713850);
        if (rep()->ref > 0 || less<const char *>()(s, data()) || less<const char *>()(data() + size(), s))
            return func_0049C0A4(this, data(), data() + size(), s, s + n);
        u32 pos = s - data();
        if (pos >= n)
            memcpy(data(), s, n);
        else if (pos)
            memmove(data(), s, n);
        rep()->len = n;
        data()[n] = D_0072BFB4;
        return *this;
    }
} __attribute__((aligned(16)));

struct Iter {
    char **cur, **first, **last;
    char ***node;
};

struct Deque;
extern "C" void func_004A009C(Deque *, const Str *);

struct Deque {
    char ***map;
    u32 len;
    Iter start, finish;
};

struct Obj {
    u8 pad[8];
    s32 frame, state;
    Deque queue;
};

struct Packet {
    u16 size;
    u8 pad[10];
    char data[1];
};

struct Incoming {
    u8 pad[0x14];
    Packet *packet;
    volatile s32 count; /* set by the receive callback; -1 = handled */
};
extern "C" Incoming D_00742308;

extern "C" void func_00357D44(Obj *self) {
    switch (self->state) {
    case 1:
        break;
    case 2:
        if (D_00742308.count > 0) {
            char line[512];
            memcpy(line, D_00742308.packet->data, D_00742308.packet->size - 12);
            Str s(line);
            if (s.find(Str(D_00713838)) != (u32)-1) {
                s.erase(0, 4);
                /* push_back: only the slow path takes the queue's own address */
                Deque *queue = &self->queue;
                if (self->queue.finish.cur != self->queue.finish.last - 1) {
                    if (self->queue.finish.cur)
                        func_00626FB0(self->queue.finish.cur, &s);
                    ++self->queue.finish.cur;
                } else {
                    func_004A009C(queue, &s);
                }
            }
            D_00742308.count = -1;
        } else if ((self->frame & 15) == 1) {
            char ping[128];
            sprintf(ping, D_00713840, self->frame);
            Str text;
            text.assign(ping);
            func_00359470(self, &text);
        }
        func_00357C84(self);
        break;
    }
}
