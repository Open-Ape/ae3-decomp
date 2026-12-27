// costumeBgm_load: loads the sound group of one of eight kinds ("p_1" .. "p_11"). When the group changed, its effects are
// activated and, unless told not to, its music file is started from /sound/bgm: the path of the group's entry
// without its last three characters. Names are inferred.
#include "common.h"

/* The allocator lifetime and string layout follow costumeVoices_load. */
struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;
struct Manager;
struct Bank;
struct Name { u128 a, b; };
struct Info { u8 pad[0x60]; char name[1]; };
struct InputIteratorTag {};

extern "C" {
u32 strlen(const char *) throw();
s32 memcmp(const void *, const void *, u32) throw();
void string_constructWithCString(String *, const char *, const Alloc *) throw();
String &string_assignCharsN(String *, const char *, u32) throw();
String &string_assign(String *, const String &) throw();
void string_Rep_M_dispose(Rep *, Alloc *) throw();
void allocator_destruct_Char(Alloc *) throw();
void allocator_destruct_base_Char(String *) throw();
void string_M_leak_hard(String *) throw();
String &string_M_replace_charRange(String *, char *, char *, const char *, const char *, InputIteratorTag) throw();
void stageFiles_endPreload(void) throw();
void *operator_new(s32) throw();
s32 Sound_construct(Manager *) throw();
s32 Sound_createState(Manager *) throw();
void mgsSounds_unload(void) throw();
void costumeBgm_unload(void) throw();
Name Octaword_fromText(const char *) throw();
Info *Sound_findBgmRow(Manager *, const Name &) throw();
Bank *Sound_getBgmTable(Manager *) throw();
Info *ExdbBgmDesc_findRow(Bank *, const Name &) throw();
void loadedMusicBanks_add(const char *) throw();
void SoundBgm_beginCostumeLoad(void) throw();
void SoundBgm_endCostumeLoad(void) throw();
s32 bgm_load(const char *, bool) throw();
void costumeVoices_load(const char *) throw();
s32 SoundBdLoader_request(s32, const char *, s32, const char *, const char *, s32) throw();

extern const char D_0072BFB4;               // the string's terminating zero
/* matching device: a weak declaration keeps the load of the manager in a branch-likely delay slot, as in
   bgm_load. */
extern Manager *D_006B3EB0 __attribute__((weak));
extern s32 D_00697F10;
extern s32 D_00697F3C;
extern bool D_00697F96;
extern s32 D_006981D8;
extern s32 D_00744CD8;
extern const char D_00714180[];             // "/sound/bgm"
extern const char D_00714510[];             // "p_2"
extern const char D_00714518[];             // "p_1"
extern const char D_00714520[];             // "bgm"
extern const char D_00714528[];             // "p_7"
extern const char D_00714530[];             // "p_8"
extern const char D_00714538[];             // "p_9"
extern const char D_00714540[];             // "p_10"
extern const char D_00714548[];             // "p_11"
}

template <class T> inline const T &min(const T &a, const T &b) { if (b < a) return b; return a; }

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { string_constructWithCString(this, s, &a); }
    ~String()
    {
        Alloc a;
        string_Rep_M_dispose(rep(), &a);
        allocator_destruct_Char(&a);
        allocator_destruct_base_Char(this);
    }
    Rep *rep() const { return &((Rep *)p)[-1]; }
    u32 size() const { return rep()->len; }
    const char *c_str() const
    {
        const char &zero = D_0072BFB4;
        p[rep()->len] = zero;
        return p;
    }
    String &operator=(const char *s) { return string_assignCharsN(this, s, strlen(s)); }
    String &operator=(const String &s) { return string_assign(this, s); }
    s32 compare(const String &str) const
    {
        u32 size = this->size();
        u32 osize = str.size();
        s32 r = memcmp(p, str.p, min(size, osize));
        if (!r)
            r = size - osize;
        return r;
    }
    void leak() { if (rep()->ref >= 0) string_M_leak_hard(this); }
    char *end() { leak(); return p + size(); }
    void erase(char *pos)
    {
        string_M_replace_charRange(this, pos, pos + 1, p, p, InputIteratorTag());
        rep()->ref = -1;
    }
} __attribute__((aligned(16)));

static inline bool operator!=(const String &a, const String &b) { return a.compare(b) != 0; }

extern "C" String D_00744CE8;               // name of the loaded group

static inline Manager *getManager()
{
    if (D_006B3EB0 == 0) {
        Manager *m = (Manager *)operator_new(0x34);
        Sound_construct(m);
        D_006B3EB0 = m;
    }
    if (D_00697F10 == 0) {
        Sound_createState(D_006B3EB0);
    }
    return D_006B3EB0;
}

extern "C" void costumeBgm_load(s32 kind, bool silent)
{
    mgsSounds_unload();
    costumeBgm_unload();
    String name(D_00714510);
    switch (kind) {
    case 1: name = D_00714518; break;
    case 2: name = D_00714528; break;
    case 3: name = D_00714530; break;
    case 0:
    case 4: name = D_00714510; break;
    case 5: name = D_00714538; break;
    case 6: name = D_00714540; break;
    case 7: name = D_00714548; break;
    }
    bool changed = name != D_00744CE8;
    if (changed) stageFiles_endPreload();
    loadedMusicBanks_add(Sound_findBgmRow(getManager(), Octaword_fromText(name.c_str()))->name);
    SoundBgm_beginCostumeLoad();
    D_00744CD8 = bgm_load(name.c_str(), changed);
    SoundBgm_endCostumeLoad();
    if (changed) {
        costumeVoices_load(name.c_str());
        if (!silent) {
            Bank *bank = Sound_getBgmTable(getManager());
            String path(ExdbBgmDesc_findRow(bank, Octaword_fromText(name.c_str()))->name);
            for (s32 i = 0; i < 3; i++) path.erase(path.end() - 1);
            SoundBdLoader_request(D_006981D8, path.c_str(), D_00697F3C, D_00714180, D_00714520, 0);
        }
    }
    D_00744CE8 = name;
    D_00697F96 = true;
}
