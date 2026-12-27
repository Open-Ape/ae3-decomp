// Creates an object for a 32-byte name: rejects names that soundEffect_isNameRejected/soundFilter_isDemoMuted flag, looks the
// entry up by its alternate name (mgsVoices_getName) or else by the name itself, logs D_00713AC0 if none is
// found; otherwise builds a descriptor (SoundEffectParams_construct), news a 0xD0-byte object from it, keeps its handle
// in owner->list (std::vector push_back, GCC 3.2 shape) when valid, and calls SoundEffectManager_playVibration(name, 0x7F).
#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

struct Name { char s[32]; } __attribute__((aligned(16)));

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() : _M_current(_Iterator()) {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
};

typedef s32 _Tp;
typedef __normal_iterator<_Tp *> iterator;

struct vector;
extern "C" void vector_insert_SoundHandle(vector *v, iterator __position, const _Tp &__x) throw();

struct vector {
    _Tp *_M_start;
    _Tp *_M_finish;
    _Tp *_M_end_of_storage;
    iterator end() { return iterator(_M_finish); }
    void push_back(const _Tp &__x)
    {
        if (_M_finish != _M_end_of_storage) {
            new (_M_finish) _Tp(__x);
            ++_M_finish;
        } else
            vector_insert_SoundHandle(this, end(), __x);
    }
};

struct Owner {
    vector list;
    s32 pad[3];
    s32 f18;
};

struct Elem {
    Name name;
    char pad[0x6C - 0x20];
    s32 f6C;
    s32 pad70;
    s32 f74;
};

struct Desc {
    char pad0[0xC];
    u8 fC;
    char pad[0x80 - 0xD];
};

struct Self {
    Owner *owner;
};

struct Obj;

extern "C" {
extern char D_00713AC0[];
#ifdef VERSION_SCPS_15096
extern char D_JP_006F0B90[];
#endif
extern s32 D_00697F90;
s32 soundEffect_isNameRejected(const Name *n) throw();
s32 soundFilter_isDemoMuted(const Name *n) throw();
Name mgsVoices_getName(const Name &n) throw();
Elem *SoundEffectManager_findRow(Self *self, const Name *n) throw();
s32 SoundResource_getVabId(s32 a) throw();
Desc SoundEffectParams_construct(s32 a, s32 b, s32 c, Name n) throw();
void *operator_new(s32 size) throw();
void SoundEffect_construct(Obj *o, const Desc &d) throw();
s32 SHandle_create(Obj *o) throw();
s32 SHandle_isAlive(s32 h) throw();
s32 SHandle_h2p(s32 h) throw();
#ifdef VERSION_SCPS_15096
void ScrollConsole_print(s32 a, const char *fmt, ...) throw();
#else
void ScrollConsole_print(s32 a, const char *fmt, const char *n) throw();
#endif
void SoundEffectManager_playVibration(Self *self, Name n, s32 c) throw();
}

extern "C" s32 SoundEffectManager_play(Self *self, const Name &k)
{
    Name key = k;
    if (soundEffect_isNameRejected(&key))
        return 0;
    if (soundFilter_isDemoMuted(&key))
        return 0;
    Name alt = mgsVoices_getName(key);
    Elem *e;
    if (SoundEffectManager_findRow(self, &alt))
        e = SoundEffectManager_findRow(self, &alt);
    else
        e = SoundEffectManager_findRow(self, &key);
    if (e != 0) {
        Desc d = SoundEffectParams_construct(SoundResource_getVabId(self->owner->f18), e->f6C, e->f74, e->name);
        d.fC = 0;
        Obj *o = (Obj *)operator_new(0xD0);
        SoundEffect_construct(o, d);
        s32 h = SHandle_create(o);
        if ((u8)SHandle_isAlive(h))
            self->owner->list.push_back(h);
#ifdef VERSION_SCPS_15096
        ScrollConsole_print(SHandle_h2p(D_00697F90), D_JP_006F0B90, e->name.s, e->f6C, e->f74);
#endif
        SoundEffectManager_playVibration(self, e->name, 0x7F);
        return h;
    } else {
        ScrollConsole_print(SHandle_h2p(D_00697F90), D_00713AC0, alt.s);
        return 0;
    }
}
