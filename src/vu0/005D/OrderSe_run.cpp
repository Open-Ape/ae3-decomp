/* Stops all sound, or plays the named sound at an actor or without a position.
 * Built with -mvu0-use-vf1-vf31 like its neighbours. */
#include "m2c_ee_packed.h"
#include "name_compare.h"

/* A 32-byte packed name, compared one quadword at a time. */
struct Name { s128 q[2]; };
/* matching device: the words give the name argument its own alias set, apart from the position. */
struct Text { u64 w[4]; } __attribute__((aligned(16)));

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
void allocator_destruct_Char(Alloc *) throw();
void string_destruct(String *) throw();
const char &string_at(String *, u32) throw();
}
inline Alloc::~Alloc() throw() { allocator_destruct_Char(this); }
struct String {
    char *data;
    String(const char *text, const Alloc &alloc = Alloc()) throw();
    ~String() { string_destruct(this); }
    const char &operator[](u32 i) { return string_at(this, i); }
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
        return MatchLow(sound.q[0], const_cast<Name &>(slot), low, high) && sameName(sound.q[1], high);
    }
    bool HasNoActor() const { return emptyName(actor.q[0]) && emptyName(actor.q[1]); }
};

extern "C" {
extern const Name D_007176D0, D_007176F0;
void sound_stopAll();
void sound_stopAllVoices();
void *sound_playUnfiltered(const Name &);
void sound_ignoreVolume(void *, s32);
void playSoundIfNamed(const Name &);
Actor *entities_find(const Name *);
void soundFilter_requestActorStop(const Name &);
s32 sound_playUnfilteredAt(const Text &, s128, s32, f32);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
s32 SHandle_isAlive(s32);
void *SHandle_h2p(s32);
void SoundEffect_followEntity(void *, const Text &);
s32 OrderSe_run(Action *self);
}

s32 OrderSe_run(Action *self)
{
    /* matching device: the unnamed copy keeps the test in a flag. */
    if (self->IsSound(Temp(), D_007176D0) && self->HasNoActor()) {
        sound_stopAll();
        sound_stopAllVoices();
        return 1;
    }
    Name first;
    const Name *target = &self->actor;
    if (self->HasNoActor()) {
        if (IsStream(self->sound)) {
            first = self->sound;
            void *stream = sound_playUnfiltered(first);
            if (stream)
                sound_ignoreVolume(stream, (s32)(self->volume * 127.0f));
        } else {
            first = self->sound;
            playSoundIfNamed(first);
        }
        return 1;
    }
    Actor *actor = entities_find(target);
    if (!actor)
        return 1;
    const Name *name = &self->sound;
    Name second;
    Text third;
    if (self->IsSound(first, D_007176F0)) {
        second = self->actor;
        soundFilter_requestActorStop(second);
        return 1;
    }
    s32 id;
    if (IsStream(*name)) {
        third = *(const Text *)&self->sound;
        id = sound_playUnfilteredAt(third, actor->position, 0, 1.0f);
    } else {
        id = sound_playAt(name, actor->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    }
    if ((u8)SHandle_isAlive(id)) {
        void *channel = SHandle_h2p(id);
        third = *(const Text *)&self->actor;
        SoundEffect_followEntity(channel, third);
    }
    return 1;
}
