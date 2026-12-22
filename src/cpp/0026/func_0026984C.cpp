/* Bind a model's named material and node overrides to its animation tracks and apply the bound values. */
#include "common.h"
#include "m2c_ee_packed.h"

struct Name {
    s128 lo, hi;
    bool empty() const
    {
        s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(lo, 0));
        s32 same;
        /* matching device: nor/sltiu tail that turns the four EE comparison lanes into one flag. */
        asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(same) : "r"((u64)packed));
        return same;
    }
};

/* Minimal std::vector as libstdc++ writes it; its layered size() keeps the loop tests out of line. */
template <typename _Iterator, typename _Ref>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
    _Ref operator*() const { return *_M_current; }
};
template <typename _IL, typename _IR, typename _RL, typename _RR>
inline int operator-(const __normal_iterator<_IL, _RL> &a, const __normal_iterator<_IR, _RR> &b) { return a.base() - b.base(); }

template <typename T>
struct Vector {
    T *_M_start;
    T *_M_finish;
    T *_M_end_of_storage;
    __normal_iterator<T *, T &> begin() { return __normal_iterator<T *, T &>(_M_start); }
    __normal_iterator<T *, T &> end() { return __normal_iterator<T *, T &>(_M_finish); }
    __normal_iterator<const T *, const T &> begin() const { return __normal_iterator<const T *, const T &>(_M_start); }
    __normal_iterator<const T *, const T &> end() const { return __normal_iterator<const T *, const T &>(_M_finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 n) { return *(begin() + n); }
};

struct Texture {
    u8 pad0[0x1C];
    s32 value;
};
struct Channel {
    u8 pad0[4];
    s16 joint;
    u8 pad6[2];
    u8 enabled;
};
struct Track {
    struct Head {
        u8 pad0[0xC];
        u8 used;
    } *head;
    u8 pad4[0xC];
};
struct Anim;

struct TextureSwap {
    Name name;
    s32 id;
    s32 value;
    Texture *target;
    s32 level;
    u8 disabled;
    u8 pad31[0xF];
};
struct FieldSwap {
    Name name;
    u32 index;
    void *packet;
    s32 field;
    u8 pad2C[4];
    s32 value;
    u8 pad34[0xC];
};
struct JointSwap {
    Name name;
    Channel *channel;
    u8 pad24[0xC];
};

struct Overrides {
    u8 pad0[0x40];
    Vector<TextureSwap> *textures;
    Vector<FieldSwap> *first;
    Vector<FieldSwap> *second;
    Vector<JointSwap> *joints;
};
struct Model {
    u8 pad0[0x10];
    u8 anim[4];
};

extern "C" {
u32 func_003A7028(void *);
Track *func_003A7040(void *, u32);
s32 func_003A70C0(void *, const Name *);
Track *func_003A7088(void *, const Name *);
s32 func_003A7168(void *, const Name *);
u32 func_003A7238(void *);
Track *func_003A7250(void *, u32);
u32 func_003A6D00(Track *);
void **func_003A6D18(Track *, u32);
u32 func_003A6D88(Track *);
Channel **func_003A6DA0(Track *, u32);
s32 func_003AF1B8(void *);
s32 func_003AF278(void *);
s32 func_003AF2D8(void *, s32 *);
s32 func_003AF3B8(void *, s32 *);
s32 func_003AF088(Model *);
void func_0026984C(Overrides *self, Model *model, s32 level);
}

void func_0026984C(Overrides *self, Model *model, s32 level)
{
    void *anim = model->anim;
    u32 count = func_003A7028(anim);

    if (self->textures) {
        for (u32 i = 0; i < self->textures->size(); i++) {
            TextureSwap &swap = (*self->textures)[i];
            if (level < swap.level)
                continue;
            if (swap.disabled)
                continue;
            if (!swap.target) {
                for (u32 t = 0; t < count; t++) {
                    Track *track;
                    if (!swap.name.empty()) {
                        if (!func_003A70C0(anim, &swap.name))
                            break;
                        track = func_003A7088(anim, &swap.name);
                        t = count;
                    } else {
                        track = func_003A7040(anim, t);
                    }
                    u32 n = func_003A6D00(track);
                    for (u32 k = 0; k < n; k++) {
                        Texture *tex = *(Texture **)func_003A6D18(track, k);
                        if (tex->value == swap.id) {
                            swap.target = tex;
                            track->head->used = 1;
                            break;
                        }
                    }
                    if (swap.target)
                        break;
                }
            }
            if (swap.target)
                swap.target->value = swap.value;
        }
    }
    if (self->first) {
        for (u32 i = 0; i < self->first->size();) {
            FieldSwap &swap = (*self->first)[i++];
            if (!swap.packet) {
                if (func_003A70C0(anim, &swap.name)) {
                    Track *track = func_003A7088(anim, &swap.name);
                    if (swap.index < func_003A6D00(track)) {
                        void *packet = func_003A6D18(track, swap.index);
                        swap.field = func_003AF1B8(packet);
                        if (swap.field) {
                            swap.packet = packet;
                            track->head->used = 1;
                        }
                    }
                }
            }
            if (swap.packet)
                func_003AF2D8(swap.packet, &swap.value);
        }
    }
    if (self->second) {
        for (u32 i = 0; i < self->second->size();) {
            FieldSwap &swap = (*self->second)[i++];
            if (!swap.packet) {
                if (func_003A70C0(anim, &swap.name)) {
                    Track *track = func_003A7088(anim, &swap.name);
                    if (swap.index < func_003A6D00(track)) {
                        void *packet = func_003A6D18(track, swap.index);
                        swap.field = func_003AF278(packet);
                        if (swap.field) {
                            swap.packet = packet;
                            track->head->used = 1;
                        }
                    }
                }
            }
            if (swap.packet)
                func_003AF3B8(swap.packet, &swap.value);
        }
    }
    if (self->joints) {
        for (u32 i = 0; i < self->joints->size(); i++) {
            JointSwap &swap = (*self->joints)[i];
            s32 joint = func_003A7168(anim, &swap.name);
            if (joint >= 0) {
                u32 tracks = func_003A7238(anim);
                for (u32 t = 0; t < tracks; t++) {
                    Track *track = func_003A7250(anim, t);
                    u32 n = func_003A6D88(track);
                    for (u32 k = 0; k < n; k++) {
                        Channel *channel = *func_003A6DA0(track, k);
                        if (channel->joint == joint) {
                            channel->enabled = 0;
                            swap.channel = channel;
                        }
                    }
                }
            }
        }
    }
    func_003AF088(model);
}
