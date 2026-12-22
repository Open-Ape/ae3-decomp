/* Put back what each override replaced: textures, colour fields and joints. */
#include "common.h"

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
    __normal_iterator<const T *, const T &> begin() const { return __normal_iterator<const T *, const T &>(_M_start); }
    __normal_iterator<const T *, const T &> end() const { return __normal_iterator<const T *, const T &>(_M_finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 n) { return *(begin() + n); }
};

struct Name { u128 lo, hi; };
struct Texture { u8 pad0[0x1C]; s32 value; };
struct Channel { u8 pad0[8]; u8 enabled; };
struct Model;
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
    u8 pad2C[0x14];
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

extern "C" {
s32 func_003AF2D8(void *, s32);
s32 func_003AF3B8(void *, s32);
s32 func_003AF088(Model *);

void func_00269C7C(Overrides *self, Model *model)
{
    if (self->textures) {
        for (u32 i = 0; i < self->textures->size();) {
            TextureSwap &swap = (*self->textures)[i++];
            if (swap.target) {
                swap.target->value = swap.id;
                swap.target = 0;
            }
        }
    }
    if (self->first) {
        for (u32 i = 0; i < self->first->size();) {
            FieldSwap &swap = (*self->first)[i++];
            if (swap.packet) {
                func_003AF2D8(swap.packet, swap.field);
                swap.packet = 0;
            }
        }
    }
    if (self->second) {
        for (u32 i = 0; i < self->second->size();) {
            FieldSwap &swap = (*self->second)[i++];
            if (swap.packet) {
                func_003AF3B8(swap.packet, swap.field);
                swap.packet = 0;
            }
        }
    }
    if (self->joints) {
        for (u32 i = 0; i < self->joints->size(); i++) {
            JointSwap &swap = (*self->joints)[i];
            if (swap.channel)
                swap.channel->enabled = 1;
        }
        func_003AF088(model);
    }
}
}
