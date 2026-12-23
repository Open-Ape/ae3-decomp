/* matching device: -mvu0-use-vf1-vf31 for the masked translation moves. */
#include "game/entity/ChangeAreaEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: the unit W vector supplies the basis and the default position. */
register Vec unit asm("vf0");

/* matching device: names are held as 64-bit words and compared as two quadwords. */
struct Name { long long q[4]; } __attribute__((aligned(16)));
#define L(n) (*(s128 *)&(n).q[0])
#define H(n) (*(s128 *)&(n).q[2])
/* matching device: used where the order of the stores matters. */
#define ROW(x) (*(volatile s128 *)&(x))
struct Matrix { s128 x, y, z, w; };
/* matching device: a matrix held as 64-bit words. */
struct Words { long long q[8]; } __attribute__((aligned(16)));
struct Entry { s128 pos, direction, size; Matrix matrix; };
/* matching device: one row held as two 64-bit words. */
struct Pair { long long q[2]; } __attribute__((aligned(16)));
struct Volume { u8 pad[0x20]; s128 pos; s128 direction; s128 size; };

extern "C" {
extern const char ChangeAreaEntity_vtable[], D_007172F0[], D_00717300[], D_00717318[], D_00717320[], D_00717340[], D_00717348[];
void Entity_construct_base(ChangeAreaEntity *, const char *, s32, const Name &, s32);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_00381CCC(void *, ChangeAreaEntity *);
void func_0037D5C0(void *);
void func_00379B9C(Entry *, const Name &, s32);
void func_0037C384(ChangeAreaEntity *);
void func_0037BDC8(Name *, const char *, const char *);
}

struct Alloc { Alloc() {} char pad; } __attribute__((aligned(16)));
struct Rep { s32 len, cap, ref; };
struct String;

extern "C" {
extern char D_0072BFB4;
void func_00627128(String *s, const char *str, const Alloc *a) throw();
void func_00626FB0(String *d, const String *s) throw();
void func_00626D48(Rep *r, Alloc *a) throw();
void func_00626C70(Alloc *a) throw();
void func_00626C68(String *s) throw();
void Octaword_fromText(Name *, const char *s) throw();
}

struct String {
    char *p;
    String(const char *s, const Alloc &a = Alloc()) { func_00627128(this, s, &a); }
    String(const String &o) { func_00626FB0(this, &o); }
    ~String()
    {
        Alloc a;
        func_00626D48((Rep *)p - 1, &a);
        func_00626C70(&a);
        func_00626C68(this);
    }
    const char *c_str() const { p[((Rep *)p - 1)->len] = D_0072BFB4; return p; }
} __attribute__((aligned(16)));

extern "C" String func_0049BF08(const String &a, const String &b) throw();
inline String operator+(const String &a, const String &b) { return func_0049BF08(a, b); }

/* matching device: reduce four equal lanes to a single flag. */
static inline s32 equal(s128 a, s128 b)
{
    s128 halves = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~(u64)halves));
    return result;
}
static inline bool matches(const Name &a, const Name &b)
{
    return equal(L(a), L(b)) && equal(H(a), H(b));
}

/* matching device: passing the flag through a helper keeps its byte conversion. */
static inline bool flagOf(bool value) { return value; }

static inline bool present(const Name &name)
{
    s32 result = equal(L(name), 0) && equal(H(name), 0);
    return result ^ 1;
}

static inline void put(s128 *d, s128 v) { *d = v; }
static inline s128 zero()
{
    /* matching device: build the default vector from packed zero words. */
    return m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
}

static inline void mul(Matrix *r, const Matrix &a, const Matrix &b) { func_00441F40(r); func_00441F70(r, &a, &b); }
/* matching device: expand the masked moves and two row copies in place. */
#define TRANSLATE(first, copy, pos) \
    do { \
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)); \
        s128 y = m2c_ee_pcpyud(w, 0); \
        s128 x = m2c_ee_prot3w(y); \
        s128 z = m2c_ee_prot3w(x); \
        Vec point; \
        point = __builtin_mips5900_vmove(7, (Vec)pos, point); \
        point = __builtin_mips5900_vmove(8, unit, point); \
        w = (s128)point; \
        (first).w = w; \
        (first).x = x; \
        (first).y = y; \
        (first).z = z; \
        (copy).x = (first).x; \
        (copy).y = (first).y; \
        (copy).z = (first).z; \
        (copy).w = (first).w; \
    } while (0)

extern "C" void ChangeAreaEntity_construct(ChangeAreaEntity *self, const Name &key, Volume *source, Volume *other,
                              Name first, Name second, Name third, Name fourth, bool flag)
{
    Matrix combined, trans, work, temp;
    Name blank;
    Entry entry;
    Name pattern, lookup;

    Entity_construct_base(self, D_007172F0, sizeof(ChangeAreaEntity), key, 5);
    *(const char **)self = ChangeAreaEntity_vtable;
    func_00441F40((Matrix *)self->transform);
    self->source = source;
    self->leaving = false;
    (s128 &)self->box.position = source->pos;
    /* matching device: this row is copied as two 64-bit words. */
    *(Pair *)&self->box.rotation = *(Pair *)&source->direction;
    (s128 &)self->box.size = source->size;
    put((s128 *)&self->preloadBox.position, other ? other->pos : (s128)unit);
    put((s128 *)&self->preloadBox.rotation, other ? (s128)other->direction : (s128)zero());
    put((s128 *)&self->preloadBox.size, other ? other->size : (s128)zero());
    *(Name *)&self->nextArea = first;
    *(Name *)&self->nextSpawn = second;
    *(Name *)&self->transmitterPlace = third;
    func_00441F40((Matrix *)self->transmitterMatrix);
    *(Name *)&self->untilTrigger = fourth;
    self->ticks = 0;
    self->preloading = false;
    self->framesAway = 0;
    self->forceClear = flag;
    self->transmitterType = 3;
    func_00381CCC(&self->visibility, self);
    func_0037D5C0(self->messages);

    {
        s128 pos = (s128)((Volume *)self->source)->pos;
        func_00441F40(&work);
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        Vec point;
        point = __builtin_mips5900_vmove(7, (Vec)pos, point);
        point = __builtin_mips5900_vmove(8, unit, point);
        work.w = (s128)point;
        work.x = x;
        work.y = y;
        work.z = z;
        /* matching device: copy the matrix as 64-bit words. */
        *(Words *)&trans = *(Words *)&work;
    }
    s128 direction = (s128)((Volume *)self->source)->direction;
    func_00441F40(&temp);
    work = *func_00359E74(&temp, direction);
    mul(&combined, trans, work);
    *(Matrix *)self->transform = combined;

    s32 low;
    bool none;
    {
        func_00441F40(&work);
        s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
        s128 y = m2c_ee_pcpyud(w, 0);
        s128 x = m2c_ee_prot3w(y);
        s128 z = m2c_ee_prot3w(x);
        /* matching device: empty asm keeps z in its own register. */
        asm("" : "+r"(z));
        none = false;
        low = equal(L(*(Name *)&self->transmitterPlace), 0);
        /* matching device: the volatile stores keep the identity rows and the blank name in this order. */
        ROW(((Matrix *)self->transmitterMatrix)->y) = y;
        ROW(work.y) = y;
        ROW(temp.y) = y;
        ROW(((Matrix *)self->transmitterMatrix)->z) = z;
        ROW(((Matrix *)self->transmitterMatrix)->w) = w;
        ROW(((Matrix *)self->transmitterMatrix)->x) = x;
        ROW(work.w) = w;
        ROW(L(blank)) = 0;
        ROW(work.x) = x;
        ROW(H(blank)) = 0;
        ROW(work.z) = z;
        ROW(temp.x) = x;
        ROW(temp.z) = z;
        /* matching device: empty asm keeps the last row after the others. */
        asm("");
        temp.w = w;
    }
    /* matching device: compare with a plain zero, the blank name is all zero. */
    if (low)
        none = equal(H(*(Name *)&self->transmitterPlace), 0);
    bool isEmpty = flagOf(none);
    if (isEmpty) {
        s128 pos = (s128)self->box.position;
        func_00441F40(&work);
        TRANSLATE(work, temp, pos);
        *(Matrix *)self->transmitterMatrix = temp;
    } else {
        lookup = *(Name *)&self->transmitterPlace;
        func_00379B9C(&entry, lookup, 1);
        *(Matrix *)self->transmitterMatrix = entry.matrix;
    }
    func_0037C384(self);
    func_0037BDC8(&lookup, D_00717300, D_00717318);
    if (present(lookup)) {
        Octaword_fromText(&pattern, D_00717320);
        if (matches(lookup, pattern)) {
            self->transmitterType = 5;
        } else {
            Octaword_fromText(&blank, D_00717348);
            if (matches(lookup, blank))
                self->transmitterType = 3;
        }
    }
    String label = String((const char *)&self->nextArea) + String(D_00717340);
    Octaword_fromText(&pattern, label.c_str());
    *(Name *)&self->bananaName = pattern;
}

#undef TRANSLATE
#undef ROW
#undef L
#undef H
