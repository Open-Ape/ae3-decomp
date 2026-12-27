// fontFiles_loadMain: sets the name string of the object at D_0063F968 (+4) to name, looks it up with textSystem_loadFont and,
// if found, applies Font_setLetterGap(node, 1.5f) when name is "vagrounded_18x18.apefnt", then calls letterMetrics_setForFont(name).
// The first string is a block-scoped String, the second a TmpString temporary; TmpString derives from String so the
// two share one stack slot. The first has _M_dispose inlined, the second calls the out-of-line copy (string_Rep_M_dispose), as
// in retail. The condition temporary keeps the bool in an unpromoted register (the andi 0xff).
#include "common.h"

struct Alloc { Alloc() throw() {} char pad; } __attribute__((aligned(16)));
struct Rep;
struct String { char *p; } __attribute__((aligned(16)));
extern "C" {
void allocator_destruct_Char(Alloc *a) throw();
void allocator_destruct_base_Char(String *s) throw();
void string_constructWithCString(String *s, const char *str, const Alloc *a) throw();
void string_Rep_M_destroy(Rep *r, const Alloc *a) throw();
void string_Rep_M_dispose(Rep *r, const Alloc *a) throw();
String *string_assign(char **a, const String *b) throw();
s32 string_compareCString(const String *s, const char *str) throw();
}

static inline s32 exchange_and_add(s32 *p, s32 v) { s32 r = *p; *p += v; return r; }

struct Rep {
    s32 len, cap, ref;
    void dispose(const Alloc *a) { if (exchange_and_add(&ref, -1) <= 0) string_Rep_M_destroy(this, a); }
};

/* ~basic_string with _M_dispose inlined */
static inline void destroy_inline(String *s)
{
    Alloc a;
    ((Rep *)s->p - 1)->dispose(&a);
    allocator_destruct_Char(&a);
    allocator_destruct_base_Char(s);
}

/* std::string temporary; its ~basic_string calls the out-of-line _M_dispose */
struct TmpString : String {
    TmpString(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~TmpString()
    {
        Alloc a;
        string_Rep_M_dispose((Rep *)p - 1, &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
};

/* operator==(const string &, const char *) */
static inline bool equals(const String &s, const char *str) { return string_compareCString(&s, str) == 0; }

struct Global {
    s32 f0;
    char *name;
};

extern "C" {
extern Global *D_0063F968;
extern char D_006DBEA8[];
s32 textSystem_loadFont(char **s) throw();
void Font_setLetterGap(s32 node, f32 v) throw();
void letterMetrics_setForFont(const char *name) throw();
}

#ifdef VERSION_SCPS_15096
extern "C" void fontFiles_setLetterOffsets(void);

static inline void assignName(char **dst, const String &value)
{
    string_assign(dst, &value);
}

/* Loads a main font by its file name and, if it was not loaded before, enters the letter widths that belong to it. */
extern "C" void fontFiles_loadMain(const char *name)
{
    char **dst = &D_0063F968->name;
    assignName(dst, TmpString(name));
    textSystem_loadFont(&D_0063F968->name);
    fontFiles_setLetterOffsets();
}
#else
/* Loads a main font by its file name and, if it was not loaded before, enters the letter widths that belong to it. */
extern "C" void fontFiles_loadMain(const char *name)
{
    {
        char **dst = &D_0063F968->name;
        String s;
        Alloc a;
        string_constructWithCString(&s, name, &a);
        string_assign(dst, &s);
        destroy_inline(&s);
    }
    s32 node = textSystem_loadFont(&D_0063F968->name);
    if (node) {
        if (equals(TmpString(name), D_006DBEA8)) {
            Font_setLetterGap(node, 1.5f);
        }
        letterMetrics_setForFont(name);
    }
}
#endif
