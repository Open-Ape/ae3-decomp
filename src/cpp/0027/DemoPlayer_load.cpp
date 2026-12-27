#include "demo_disc.h"
#include "demo_stream.h"
#include "m2c_ee_packed.h"

/* Inferred GCC copy-on-write string layout. The representation precedes the text. */
struct Rep { u32 len, cap; s32 refs; };
struct Alloc { char pad; };
struct String;
struct Name { s128 lo, hi; };
struct Camera { void *vt; u8 pad[0x9C]; };

extern "C" {
u32 strlen(const char *);
void *memcpy(void *, const void *, u32);
void *memmove(void *, const void *, u32);
extern const u32 D_0072BFB0;
extern char D_0072BFB4;
extern const char D_006ED8C0[], D_006ED8D8[], D_006ED8E0[], D_006ED8E8[], D_006ED8F0[], D_006ED8F8[];
extern Name D_006ED8A0;
extern char RealTimeDemoCamera_vtable[];
extern u8 language_isEuropean;
void _ZSt20__throw_length_errorPKc(const char *);
String &string_M_replace_safe_constCharRange(String *, char *, char *, const char *, const char *);
void string_constructWithCString(String *, const char *, Alloc *);
String &string_appendCharsN(String *, const char *, u32);
void string_constructCopy(String *, const String *);
String &string_assign(String *, const String *);
String &string_append(String *, const String *);
void string_Rep_M_dispose(Rep *, Alloc *);
void allocator_destruct_Char(Alloc *);
void allocator_destruct_base_Char(String *);
void *fileReader();
void FileReader_endPreload(void *);
s32 FileReader_getDefaultAllocator(void *);
s32 FileReader_load(void *, const char *, s32, s32);
void motStream_start(const char *, s32, u8);
void Camera_construct_base(Camera *, const Name &);
void cameras_add(Camera *);
Camera *cameras_getCurrent();
Camera *cameras_change(Camera *, s32, f32);
const char *language_getCode();
#ifdef VERSION_SCES_53642
s32 string_compareCString(String *, const char *);
void Subtitles_open(void *, const char *, const char *, u8);
#else
void Subtitles_open(void *, const char *, const char *);
#endif
void DemoStream_construct(DemoStream *);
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
            string_M_replace_safe_constCharRange(this, p, p + size(), s, s + n);
        } else {
            u32 pos = s - p;
            pos >= n ? memcpy(p, s, n) : pos ? memmove(p, s, n) : 0;
            rep()->len = n;
            p[n] = D_0072BFB4;
        }
    }
    void append(const char *s) { string_appendCharsN(this, s, strlen(s)); }
    void destroy(Alloc *a) {
        string_Rep_M_dispose(rep(), a);
        allocator_destruct_Char(a);
        allocator_destruct_base_Char(this);
    }
};

#ifdef VERSION_SCPS_15096
/* The sum of two strings; the later versions add to one string instead. */
extern "C" void string_concat(String *, const String *, const String *);
#endif

/* The class of demo_player.h with its strings as members of a class, and with a member of the subtitles. */
struct DemoPlayer {
    DemoStream *stream;
    Camera *previousCamera;
    Camera *camera;
    u8 pad0C[0x14];
    String name, path;
    u8 pad28[8];
    u8 subtitles[0x30];
    s128 offset; /* of the subtitles */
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

/* Loads the scene of a name: its data, its camera and its subtitles, and begins to read its stream. */
extern "C" void DemoPlayer_load(DemoPlayer *self, const char *name, u8 kind)
{
    Work w;
    self->name.assign(name);
    string_constructWithCString(&w.prefix, D_006ED8D8, &w.alloc);
    w.prefix.append(self->name.c_str());
    String *dest = &self->path;
    string_constructCopy(&w.path, &w.prefix);
    w.path.append(D_006ED8E0);
    string_assign(dest, &w.path);
    w.path.destroy(&w.alloc);

    void *manager = fileReader();
    FileReader_endPreload(manager);
    const char *filename = self->path.c_str();
    s32 handle = FileReader_load(manager, filename, FileReader_getDefaultAllocator(manager), 0);
    motStream_start(self->name.c_str(), handle, kind);

    Camera *cam = new Camera;
    w.key = D_006ED8A0;
    Camera_construct_base(cam, w.key);
    cam->vt = RealTimeDemoCamera_vtable;
    self->camera = cam;
    cameras_add(cam);
    self->previousCamera = cameras_getCurrent();
    cameras_change(self->camera, 0, 0.0f);

#ifdef VERSION_SCPS_15096
    string_constructWithCString(&w.root, D_006ED8E8, &w.alloc);
    const char *language = language_getCode();
    string_constructCopy(&w.localized, &w.root);
    w.localized.append(language);
    string_concat(&w.combined, &w.localized, &w.prefix);
    string_constructCopy(&w.path, &w.combined);
    w.path.append(".str");
    w.combined.destroy(&w.last);
    w.localized.destroy(&w.last);
    w.root.destroy(&w.last);
#else
    string_constructWithCString(&w.path, D_006ED8E8, &w.alloc);
    const char *region;
    if (language_isEuropean) {
        if (isDemo())
            region = D_006ED8F0;
        else
            region = "uk";
    } else {
        region = language_getCode();
    }
    w.path.append(region);
    string_constructCopy(&w.suffix, &w.prefix);
    w.suffix.append(D_006ED8F8);
    string_append(&w.path, &w.suffix);
    w.suffix.destroy(&w.alloc);
#endif

#ifdef VERSION_SCES_53642
    bool force = language_isEuropean && string_compareCString(&self->name, "s016a_c") == 0;
    Subtitles_open(self->subtitles, "/demo", name, force);
#else
    Subtitles_open(self->subtitles, "/demo", name);
#endif
    /* matching device: pack the two coordinate pairs before joining them. */
    f32 x = 0.5f;
    f32 y = 0.7477678f;
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    self->offset = m2c_ee_ppacw(zw, xy);
    DemoStream *stream = (DemoStream *)::operator new(sizeof(DemoStream));
    DemoStream_construct(stream);
    self->stream = stream;
    /* matching device: read the terminator after publishing the stream. */
    w.path.p[w.path.size()] = *(volatile char *)&D_0072BFB4;
    self->stream->initialize(w.path.p, false);
    w.path.destroy(w.lastAlloc());
    w.prefix.destroy(w.lastAlloc());
}
