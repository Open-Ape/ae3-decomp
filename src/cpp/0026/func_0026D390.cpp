#include "common.h"

struct Name {
    union {
        char s[32];
        u128 q[2];
    };
};

struct Ctx {
    char *name;
    char *type;
    char *data;
    s32 size;
};

struct Chunk {
    s32 name;
    s32 type;
    s32 data;
    s32 size;
};

struct Loader {
    s32 data;
    s32 pad4;
    s32 strings;
    s32 count;
    Chunk *chunks;
};

struct Entry {
    Name name;
    char *data;
    s32 pad[3];
};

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
typedef __normal_iterator<Entry *, Entry &> iterator;
typedef __normal_iterator<const Entry *, const Entry &> const_iterator;

struct Vec {
    Entry *_M_start;
    Entry *_M_finish;
    Entry *_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    const_iterator begin() const { return const_iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    const_iterator end() const { return const_iterator(_M_finish); }
    u32 size() const { return u32(end() - begin()); }
    Entry &operator[](u32 n) { return *(begin() + n); }
};

struct Lists {
    Vec anims;   // 0x00 i3r
    Vec texs;    // 0x0C tm2
    Vec models;  // 0x18 i3m
};

extern "C" {

int strncmp(const char *, const char *, unsigned int) throw();
int sprintf(char *, const char *, ...) throw();
double func_00428C30(Name) throw();
s32 func_00428C48(Name) throw();
Name Octaword_fromText(const char *s) throw();
s32 func_0026DDF4(Ctx *, const char *) throw();
Name func_0026DEA0(Ctx *, const char *) throw();
s32 func_0028A31C(void) throw();
s32 func_0028A3D0(s32, char *, char *, s32) throw();
s32 func_0028A3EC(s32, char *, Name *, char *) throw();
s32 func_00253074(void) throw();
s32 func_002530BC(s32, const Name &, char *, f32, f32) throw();
void func_002534CC(s32, s32, const Name &, const Name &) throw();
s32 func_00253494(s32, s32, s32) throw();
s32 func_0025F0CC(void) throw();
s32 func_0025F11C(s32, Name *, char *) throw();
s32 func_0025F320(s32, char *) throw();
s32 func_0023F4A0(void) throw();
s32 func_0023F4E8(s32, Name *, char *, s32) throw();
s32 func_002410F8(void) throw();
s32 func_00241140(s32, const Name &, const Name &, const Name &, char *) throw();
}

static inline void addParam(s32 m, s32 o, const Name &n, const Name &v)
{
    func_002534CC(m, o, n, v);
}

static inline Name zeroName()
{
    Name z;
    z.q[0] = 0;
    z.q[1] = 0;
    return z;
}

extern "C" void func_0026D390(Loader *self)
{
    s32 i;
    Chunk *c = self->chunks;

    for (i = 0; i < self->count; i++, c++) {
        Ctx ctx;
        ctx.name = (char *)(self->strings + c->name);
        ctx.type = (char *)(self->strings + c->type);
        ctx.data = (char *)(self->data + c->data);
        ctx.size = c->size;
        char *type = ctx.type;

        if (strncmp(type, "tm2", 3) == 0) {
            func_0028A3D0(func_0028A31C(), ctx.name, ctx.data, 0);
        } else if (strncmp(type, "cl2", 3) == 0) {
            s32 m = func_0028A31C();
            if (func_0026DDF4(&ctx, "pictname")) {
                Name v = func_0026DEA0(&ctx, "pictname");
                func_0028A3EC(m, ctx.name, &v, ctx.data);
            }
        } else if (strncmp(type, "i3r", 3) == 0) {
            s32 m = func_00253074();
            s32 o;
            s32 j;
            if (func_0026DDF4(&ctx, "start") && func_0026DDF4(&ctx, "end")) {
                f32 x = func_00428C30(func_0026DEA0(&ctx, "start"));
                f32 y = func_00428C30(func_0026DEA0(&ctx, "end"));
                o = func_002530BC(m, Octaword_fromText(ctx.name), ctx.data, x, y);
            } else {
                o = func_002530BC(m, Octaword_fromText(ctx.name), ctx.data, 0.0f, 10000.0f);
            }
            if (func_0026DDF4(&ctx, "auto_animation")) {
                func_002534CC(m, o, Octaword_fromText("auto_animation"), func_0026DEA0(&ctx, "auto_animation"));
            }
            for (j = 0;; j++) {
                Name buf;
                sprintf(buf.s, "anim_tex_node_%d", j);
                if (!func_0026DDF4(&ctx, buf.s))
                    break;
                func_002534CC(m, o, Octaword_fromText(buf.s), func_0026DEA0(&ctx, buf.s));
                sprintf(buf.s, "anim_tex_mat_%d", j);
                if (func_0026DDF4(&ctx, buf.s)) {
                    func_002534CC(m, o, Octaword_fromText(buf.s), func_0026DEA0(&ctx, buf.s));
                }
                sprintf(buf.s, "anim_tex_layer_%d", j);
                if (func_0026DDF4(&ctx, buf.s)) {
                    func_002534CC(m, o, Octaword_fromText(buf.s), func_0026DEA0(&ctx, buf.s));
                }
                sprintf(buf.s, "anim_tex_mod_u_%d", j);
                if (func_0026DDF4(&ctx, buf.s)) {
                    func_002534CC(m, o, Octaword_fromText(buf.s), func_0026DEA0(&ctx, buf.s));
                }
                sprintf(buf.s, "anim_tex_mod_v_%d", j);
                if (func_0026DDF4(&ctx, buf.s)) {
                    func_002534CC(m, o, Octaword_fromText(buf.s), func_0026DEA0(&ctx, buf.s));
                }
            }
            if (func_0026DDF4(&ctx, "fog")) {
                Name n = {"fog"};
                addParam(m, o, n, func_0026DEA0(&ctx, "fog"));
            }
            if (func_0026DDF4(&ctx, "prio")) {
                func_00253494(m, o, func_00428C48(func_0026DEA0(&ctx, "prio")));
            }
        } else if (strncmp(type, "i3m", 3) == 0) {
            s32 m = func_0025F0CC();
            Name n = Octaword_fromText(ctx.name);
            func_0025F11C(m, &n, ctx.data);
        } else if (strncmp(type, "chx", 3) == 0 || strncmp(type, "chb", 3) == 0) {
            s32 m = func_0023F4A0();
            Name n = Octaword_fromText(ctx.name);
            func_0023F4E8(m, &n, (char *)(self->data + c->data), c->size);
        } else if (strncmp(type, "i3c", 3) == 0) {
            if (func_0026DDF4(&ctx, "geom")) {
                Name a = func_0026DEA0(&ctx, "geom");
                if (func_0026DDF4(&ctx, "parent")) {
                    Name b = func_0026DEA0(&ctx, "parent");
                    func_00241140(func_002410F8(), Octaword_fromText(ctx.name), a, b, ctx.data);
                }
            } else {
                func_00241140(func_002410F8(), Octaword_fromText(ctx.name), zeroName(), zeroName(), ctx.data);
            }
        } else if (strncmp(type, "anx", 3) == 0) {
            func_0025F320(func_0025F0CC(), ctx.data);
        }
    }
}

extern "C" void func_0026E440(Lists *self)
{
    s32 m = func_0028A31C();
    for (u32 i = 0; i < self->texs.size(); i++) {
        func_0028A3D0(m, self->texs[i].name.s, self->texs[i].data, 0);
    }
    s32 a = func_00253074();
    for (u32 i = 0; i < self->anims.size(); i++) {
        func_002530BC(a, self->anims[i].name, self->anims[i].data, 0.0f, 10000.0f);
    }
    s32 b = func_0025F0CC();
    for (u32 i = 0; i < self->models.size(); i++) {
        func_0025F11C(b, &self->models[i].name, self->models[i].data);
    }
}
