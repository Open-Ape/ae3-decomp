/* Stops all sound, or plays the named sound at an actor or without a position.
 * Built with -mvu0-use-vf1-vf31 like its neighbours. */
#include "m2c_ee_packed.h"

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };
/* matching device: the words give the name argument its own alias set, apart from the position. */
struct Text { u64 w[4]; } __attribute__((aligned(16)));

static inline s32 Same(s128 a, s128 b)
{
    u64 mask = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 r;
    /* matching device: reduce the packed comparison to one flag. */
    __asm__("sltiu %0,%1,1" : "=r"(r) : "r"(mask));
    return r;
}

/* Copies the constant to the stack and compares its low half with the key. */
static inline s32 MatchLow(s128 key, Name &copy, s128 low, s128 &high)
{
    s128 equal = m2c_ee_pceqw(key, low);
    s128 packed;
    /* matching device: pack the comparison ahead of the first store. */
    __asm__("ppach %0,$0,%1" : "=r"(packed) : "r"(equal));
    copy.q[0] = low;
    s32 first;
    /* matching device: reduce the comparison to one flag once the low half is stored. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(first) : "r"((u64)packed), "m"(copy.q[0]));
    /* matching device: keep the last write in the branch delay slot. */
    __asm__("" : "+r"(high) : "r"(first));
    copy.q[1] = high;
    return first;
}

/* The string class of the game's C++ library: one pointer and an empty allocator. */
struct Alloc { Alloc() throw() {} ~Alloc() throw(); } __attribute__((aligned(16)));
struct String;
extern "C" {
void func_00626C70(Alloc *) throw();
void func_006271F8(String *) throw();
const char &func_006274F8(String *, u32) throw();
}
inline Alloc::~Alloc() throw() { func_00626C70(this); }
struct String {
    char *data;
    String(const char *text, const Alloc &alloc = Alloc()) throw();
    ~String() { func_006271F8(this); }
    const char &operator[](u32 i) { return func_006274F8(this, i); }
} __attribute__((aligned(16)));

/* Tells whether the name starts with "st_". */
static inline bool IsStream(const Name &name)
{
    String text((const char *)&name);
    if (text[0] == 's' && text[1] == 't' && text[2] == '_')
        return true;
    return false;
}

/* A name copy that lives only during one comparison. */
struct Temp : Name { Temp() {} };
struct Actor { u8 pad[0x30]; s128 position; };
/* Layout inferred from the name comparisons and the calls. Names are guesses. */
struct Action {
    u8 pad[0x50];
    Name sound, actor;
    f32 volume;

    bool IsSound(const Name &slot, const Name &k) const
    {
        /* matching device: hold the low half in t5 during the comparison. */
        register s128 low asm("t5") = k.q[0];
        s128 high = k.q[1];
        return MatchLow(sound.q[0], const_cast<Name &>(slot), low, high) && Same(sound.q[1], high);
    }
    bool HasNoActor() const { return Same(actor.q[0], 0) && Same(actor.q[1], 0); }
};

extern "C" {
extern const Name D_007176D0, D_007176F0;
void func_003647B8();
void func_003626D8();
void *func_00364818(const Name &);
void func_003652F8(void *, s32);
void func_0037A7D0(const Name &);
Actor *entities_find_0020B130(const Name *);
void func_003669B4(const Name &);
s32 func_0036484C(const Text &, s128, s32, f32);
s32 func_0036252C(const Name *, s128, s32, s32, s32, s32, s32, f32);
s32 func_0037052C(s32);
void *func_003704E8(s32);
void func_0035C5BC(void *, const Text &);
s32 func_005D190C(Action *self);
}

s32 func_005D190C(Action *self)
{
    /* matching device: the unnamed copy keeps the test in a flag. */
    if (self->IsSound(Temp(), D_007176D0) && self->HasNoActor()) {
        func_003647B8();
        func_003626D8();
        return 1;
    }
    Name first;
    const Name *target = &self->actor;
    if (self->HasNoActor()) {
        if (IsStream(self->sound)) {
            first = self->sound;
            void *stream = func_00364818(first);
            if (stream)
                func_003652F8(stream, (s32)(self->volume * 127.0f));
        } else {
            first = self->sound;
            func_0037A7D0(first);
        }
        return 1;
    }
    Actor *actor = entities_find_0020B130(target);
    if (!actor)
        return 1;
    const Name *name = &self->sound;
    Name second;
    Text third;
    if (self->IsSound(first, D_007176F0)) {
        second = self->actor;
        func_003669B4(second);
        return 1;
    }
    s32 id;
    if (IsStream(*name)) {
        third = *(const Text *)&self->sound;
        id = func_0036484C(third, actor->position, 0, 1.0f);
    } else {
        id = func_0036252C(name, actor->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    }
    if ((u8)func_0037052C(id)) {
        void *channel = func_003704E8(id);
        third = *(const Text *)&self->actor;
        func_0035C5BC(channel, third);
    }
    return 1;
}
