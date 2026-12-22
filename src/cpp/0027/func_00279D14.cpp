#include "m2c_ee_packed.h"

/* Inferred GCC copy-on-write string layout. The representation precedes the text. */
struct Rep { u32 len, cap; s32 refs; };
struct Alloc { char pad; };
struct String;
struct Name { s128 lo, hi; };
struct Camera { void *vt; u8 pad[0x9C]; };
struct DemoStream;

extern "C" {
u32 strlen(const char *);
void *memcpy(void *, const void *, u32);
void *memmove(void *, const void *, u32);
extern const u32 D_0072BFB0;
extern char D_0072BFB4;
extern const char D_006ED8C0[], D_006ED8D8[], D_006ED8E0[], D_006ED8E8[], D_006ED8F0[], D_006ED8F8[];
extern Name D_006ED8A0;
extern char D_006AF690[];
extern u8 D_006354D0, D_00647930;
void _ZSt20__throw_length_errorPKc(const char *);
String &func_0049C0A4(String *, char *, char *, const char *, const char *);
void func_00627128(String *, const char *, Alloc *);
String &func_00627600(String *, const char *, u32);
void func_00626FB0(String *, const String *);
String &func_00627718(String *, const String *);
String &func_00627550(String *, const String *);
void func_00626D48(Rep *, Alloc *);
void func_00626C70(Alloc *);
void func_00626C68(String *);
void *func_00252E1C();
void func_00252C38(void *);
s32 func_00252C18(void *);
s32 func_00252B3C(void *, const char *, s32, s32);
void func_002665D0(const char *, s32, u8);
void func_0020B498(Camera *, const Name &);
void func_0020B8F0(Camera *);
Camera *func_0020BA94();
Camera *func_0020BC3C(Camera *, s32, f32);
const char *func_00159C20();
#ifdef VERSION_SCES_53642
s32 func_00627EB0(String *, const char *);
void func_00289244(void *, const char *, const char *, u8);
#else
void func_00289244(void *, const char *, const char *);
#endif
void func_0024BB00(DemoStream *);
void _ZN10DemoStream10initializeEPKcb(DemoStream *, const char *, bool);
}

struct Less {
    bool operator()(const char *const &x, const char *const &y) const { return x < y; }
};
struct String {
    char *p;
    Rep *rep() const { return (Rep *)p - 1; }
    u32 size() const { return rep()->len; }
    const char *c_str() const {
        p[size()] = D_0072BFB4;
        return p;
    }
    void assign(const char *s) {
        u32 n = strlen(s);
        if (n > D_0072BFB0)
            _ZSt20__throw_length_errorPKc(D_006ED8C0);
        if (rep()->refs > 0 || Less()(s, p) || Less()(p + size(), s)) {
            func_0049C0A4(this, p, p + size(), s, s + n);
        } else {
            u32 pos = s - p;
            pos >= n ? memcpy(p, s, n) : pos ? memmove(p, s, n) : 0;
            rep()->len = n;
            p[n] = D_0072BFB4;
        }
    }
    void append(const char *s) { func_00627600(this, s, strlen(s)); }
    void destroy(Alloc *a) {
        func_00626D48(rep(), a);
        func_00626C70(a);
        func_00626C68(this);
    }
};

/* The stream object that func_0024BB00 builds; the older class is smaller. */
#ifdef VERSION_SCPS_15096
struct DemoStream { u8 pad[0x78]; };
/* The sum of two strings; the later versions add to one string instead. */
extern "C" void func_0049BF08(String *, const String *, const String *);
#else
struct DemoStream { u8 pad[0x188]; };
#endif

/* Fields inferred from the path construction and stream initialization. */
struct Demo {
    DemoStream *stream;
    Camera *previous;
    Camera *camera;
    u8 padC[0x14];
    String name, path;
    u8 pad28[8];
    u8 state[0x30];
    s128 offset;
};
/* The strings of the function; the last ones are destroyed with the allocator of lastAlloc(). */
struct Work {
    String prefix __attribute__((aligned(16)));
    Alloc alloc __attribute__((aligned(16)));
    String path __attribute__((aligned(16)));
    Name key;
#ifdef VERSION_SCPS_15096
    String combined __attribute__((aligned(16)));
    String localized __attribute__((aligned(16)));
    String root __attribute__((aligned(16)));
    Alloc last __attribute__((aligned(16)));
    Alloc *lastAlloc() { return &last; }
#else
    String suffix;
    Alloc *lastAlloc() { return &alloc; }
#endif
};

extern "C" void func_00279D14(Demo *self, const char *name, u8 kind)
{
    Work w;
    self->name.assign(name);
    func_00627128(&w.prefix, D_006ED8D8, &w.alloc);
    w.prefix.append(self->name.c_str());
    String *dest = &self->path;
#ifndef VERSION_SCPS_15096
    /* matching device: keep the path destination in a saved register across the copy. */
    asm("" : "+r"(dest) : : "memory");
#endif
    func_00626FB0(&w.path, &w.prefix);
    w.path.append(D_006ED8E0);
    func_00627718(dest, &w.path);
    w.path.destroy(&w.alloc);

    void *manager = func_00252E1C();
    func_00252C38(manager);
    const char *filename = self->path.c_str();
    s32 handle = func_00252B3C(manager, filename, func_00252C18(manager), 0);
    func_002665D0(self->name.c_str(), handle, kind);

    Camera *cam = new Camera;
    w.key = D_006ED8A0;
    func_0020B498(cam, w.key);
    cam->vt = D_006AF690;
    self->camera = cam;
    func_0020B8F0(cam);
    self->previous = func_0020BA94();
    func_0020BC3C(self->camera, 0, 0.0f);

#ifdef VERSION_SCPS_15096
    func_00627128(&w.root, D_006ED8E8, &w.alloc);
    const char *language = func_00159C20();
    func_00626FB0(&w.localized, &w.root);
    w.localized.append(language);
    func_0049BF08(&w.combined, &w.localized, &w.prefix);
    func_00626FB0(&w.path, &w.combined);
    w.path.append(".str");
    w.combined.destroy(&w.last);
    w.localized.destroy(&w.last);
    w.root.destroy(&w.last);
#else
    func_00627128(&w.path, D_006ED8E8, &w.alloc);
    w.path.append(D_006354D0 ? (D_00647930 ? D_006ED8F0 : "uk") : func_00159C20());
    func_00626FB0(&w.suffix, &w.prefix);
    w.suffix.append(D_006ED8F8);
    func_00627550(&w.path, &w.suffix);
    w.suffix.destroy(&w.alloc);
#endif

#ifdef VERSION_SCES_53642
    bool force = D_006354D0 && func_00627EB0(&self->name, "s016a_c") == 0;
    func_00289244(self->state, "/demo", name, force);
#else
    func_00289244(self->state, "/demo", name);
#endif
    /* matching device: pack the two coordinate pairs before joining them. */
    f32 x = 0.5f;
    f32 y = 0.7477678f;
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    self->offset = m2c_ee_ppacw(zw, xy);
    DemoStream *stream = (DemoStream *)::operator new(sizeof(DemoStream));
    func_0024BB00(stream);
    self->stream = stream;
    /* matching device: read the terminator after publishing the stream. */
    w.path.p[w.path.size()] = *(volatile char *)&D_0072BFB4;
    _ZN10DemoStream10initializeEPKcb(self->stream, w.path.p, false);
    w.path.destroy(w.lastAlloc());
    w.prefix.destroy(w.lastAlloc());
}
