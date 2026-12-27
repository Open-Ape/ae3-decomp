/*
 * Loads one module into the second processor (IOP). It stands alone because it contains the inside of std::ostringstream, as the C++ library
 * of the compiler has it; the original only wrote `stream << argument << std::ends` and took stream.str().
 */
#include "game/system/region.h"
#include "game/files/file_system.h"

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { u32 len, cap, ref; };
struct String;
struct OStream;
struct StringBuf;

extern "C" {
extern char D_0072BFB4;
void std_ostringstream_construct(OStream *os, s32 mode) throw();     /* the constructor of std::ostringstream */
void std_ostringstream_destruct(OStream *os) throw();               /* its destructor */
OStream *std_basic_ostream_char_insertCString(OStream *os, const char *s) throw();
OStream *std_basic_ostream_char_insertManipulator(OStream *os, OStream *(*pf)(OStream *)) throw();
OStream *std_ends_char(OStream *os) throw();             /* std::ends */
void string_Rep_M_dispose(Rep *r, Alloc *a) throw();
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
s32 iop_loadModuleFromDisc(const char *name, s32 argumentsSize, const char *arguments) throw();
s32 snprintf(char *out, s32 size, const char *format, const char *, const char *, const char *) throw();      /* snprintf */
s32 sceSifLoadModule(const char *path, s32 argumentsSize, const char *arguments) throw();
}

struct String {
    char *p;
    Rep *rep() const { return (Rep *)p - 1; }
    u32 size() const { return rep()->len; }
    const char *c_str()
    {
        u32 n = size();
        p[n] = D_0072BFB4;
        return p;
    }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
} __attribute__((aligned(16)));

extern "C" String std_basic_stringbuf_char_str(const StringBuf *sb) throw();

struct StringBuf { char pad[0x4C]; };

struct OStream {
    void *vptr;
    StringBuf sb;
    char rest[0x12C - 0x50];
    OStream(s32 mode) { std_ostringstream_construct(this, mode); }
    ~OStream() { std_ostringstream_destruct(this); }
    String str() const { return std_basic_stringbuf_char_str(&sb); }
    OStream &operator<<(const char *s) { return *std_basic_ostream_char_insertCString(this, s); }
    OStream &operator<<(OStream *(*pf)(OStream *)) { return *std_basic_ostream_char_insertManipulator(this, pf); }
} __attribute__((aligned(16)));

/*
 * The arguments follow, 0 behind the last one; each gets a 0 at its end. The module comes from the archive on the disc, from the memory
 * (iopModules_loadAll has read it), or from the computer of the developers.
 */
extern "C" s32 iop_loadModule(const char *name, const char *argument1, const char *argument2, const char *argument3,
                              const char *argument4)
{
    const char *arguments = 0;
    s32 size = 0;
    s32 result;
    OStream stream(0x10);           /* std::ios_base::out */

    if (argument1) {
        stream << argument1 << std_ends_char;
        if (argument2) {
            stream << argument2 << std_ends_char;
            if (argument3) {
                stream << argument3 << std_ends_char;
                if (argument4) {
                    stream << argument4 << std_ends_char;
                }
            }
        }
        size = stream.str().size();
        arguments = stream.str().c_str();   /* the text is deleted at once; its memory still holds it */
    }
    if (game_dataSource == DATA_FROM_CD) goto disc;
    if (game_dataSource == DATA_FROM_DVD) {
    disc:
        result = iop_loadModuleFromDisc(name, size, arguments);
    } else if (game_startSource == START_FROM_LOADER) {
        result = iopModules_start(name, size, arguments);
    } else {
        char path[0x400];
        snprintf(path, 0x400, "host0:%s%s%s", "/nas/saru3/target/", "bin/irx/3.0/", name);
        result = sceSifLoadModule(path, size, arguments);
    }
    return result;
}
