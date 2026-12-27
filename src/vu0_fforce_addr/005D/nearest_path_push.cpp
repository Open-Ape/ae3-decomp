/* matching device: compile with -Os -G0 -mvu0-use-vf1-vf31 -fforce-addr for the vector member loads. */
#include "game/entity/ForceEntity.h"
#include "m2c_ee_packed.h"
#include "game/entity/parts.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

typedef ForceEntitySegment Node;
typedef unsigned int size_t;
extern "C" {
extern const char D_00718438[];
void _ZSt20__throw_out_of_rangePKc(const char *);
}
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};
template <class T>
struct vector {
    T *_M_start, *_M_finish, *_M_end_of_storage;
    size_t size() const { return size_t(_M_finish - _M_start); }
    T &operator[](size_t n) { return *(_M_start + n); }
    vector(const Allocator & = Allocator()) : _M_start(0), _M_finish(0), _M_end_of_storage(0) {}
    void _M_range_check(size_t n) const
    {
        if (n >= size())
            _ZSt20__throw_out_of_rangePKc(D_00718438);
    }
    T &at(size_t n)
    {
        _M_range_check(n);
        return (*this)[n];
    }
};
typedef vector<Node *> Nodes;
struct _List_node_base { _List_node_base *_M_next, *_M_prev; };
template <class T>
struct _List_node : _List_node_base { T _M_data; };
struct _List_iterator_base {
    _List_node_base *_M_node;
    _List_iterator_base(_List_node_base *x) : _M_node(x) {}
    _List_iterator_base() {}
    void _M_incr() { _M_node = _M_node->_M_next; }
    bool operator!=(const _List_iterator_base &x) const { return _M_node != x._M_node; }
};
template <class T>
struct _List_iterator : _List_iterator_base {
    typedef _List_node<T> _Node;
    _List_iterator(_Node *x) : _List_iterator_base(x) {}
    _List_iterator() {}
    _List_iterator(const _List_iterator &x) : _List_iterator_base(x._M_node) {}
    T &operator*() const { return ((_Node *)_M_node)->_M_data; }
    _List_iterator &operator++() { this->_M_incr(); return *this; }
};
template <class T>
struct list {
    typedef _List_node<T> _Node;
    typedef _List_iterator<T> iterator;
    _Node *_M_node;
    iterator begin() { return (_Node *)_M_node->_M_next; }
    iterator end() { return _M_node; }
};
typedef list<u32> Links;

struct Box;
struct Matrix;
extern "C" {
void EntityTransform_construct(Box *);
void Matrix_construct(Matrix *);
}
struct Box {
    s128 pos;
    s128 pad;
    s128 size;
    s128 rows[4];
    Box() { EntityTransform_construct(this); }
};
struct Matrix {
    v4si x, y, z;
    Vec w;
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
extern const s128 D_00718440; /* "force" */
void list_unique_ForceTouch(Links *);
void vector_pushBack_ForceSegment(Nodes *, Node *const &);
void vector_free_ForceSegment(Node **, s32);
void EntityTransform_drawBox(Box *, s128, s32);
void drawDebugSphere(Vec, s128, f32);
void drawDebugArrow(s128, Vec, s128, s128);
u32 fptoui(f32);
Entity *getPlayer(void);
s128 getPlayerPosition(void);
s32 force_isPlayerNotRiding(void);
void ForceEntity_interact(ForceEntity *self);
}

static inline Vec dot3(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, b);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec normalize(Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return r;
}

/* matching device: pack four scalar lanes with the EE word operations. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return m2c_ee_ppacw(zw, xy);
}

static inline f32 low(Vec v)
{
    f32 x;
    /* matching device: extract the low lane without conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Matrix translation(Vec t)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Matrix(m);
}

void ForceEntity_interact(ForceEntity *self)
{
    Nodes nearest;
    list_unique_ForceTouch((Links *)&self->touched);
    s32 count = 0;
    for (Links::iterator it = ((Links &)self->touched).begin(); it != ((Links &)self->touched).end(); ++it) {
        Node *node = ((Nodes &)self->segments).at(*it);
        bool wanted = count < 2;
        ++count;
        if (wanted)
            vector_pushBack_ForceSegment(&nearest, node);
    }
    if (nearest.size() != 0) {
        s32 index;
        if (nearest.size() == 2) {
            s32 a = nearest[0]->index;
            s32 b = nearest[1]->index;
            if (!(a < b)) {
                /* matching device: the 64-bit step delays if-conversion until after the combine pass. */
                s64 wide = b;
                a = wide;
            }
            index = a;
        } else {
            index = nearest.at(0)->index;
        }
        Node *node = ((Nodes &)self->segments).at(index);
        f32 distance = low(dot3(normalize(node->forward), __builtin_mips5900_vsub(15, node->touch, node->center, node->touch)));

        Box origin;
        origin.pos = node->center;
        origin.size = pack(8.0f, 8.0f, 8.0f, 1.0f);
        EntityTransform_drawBox(&origin, pack(1.0f, 1.0f, 0.0f, 1.0f), 0);
        Box probe;
        probe.pos = node->touch;
        probe.size = pack(5.0f, 5.0f, 5.0f, 1.0f);
        EntityTransform_drawBox(&probe, pack(1.0f, 0.0f, 1.0f, 1.0f), 0);
        Box projected;
        projected.pos = (s128)__builtin_mips5900_vadd(15, (Vec)origin.pos, __builtin_mips5900_vmulf(15, normalize(node->forward), distance, (Vec)origin.pos), node->forward);
        projected.size = pack(7.0f, 7.0f, 7.0f, 1.0f);
        EntityTransform_drawBox(&projected, pack(0.0f, 0.0f, 1.0f, 1.0f), 0);

        Vec delta = __builtin_mips5900_vsub(15, (Vec)projected.pos, node->center, node->center);
        f32 offset = node->step * (__builtin_sqrtf(low(dot3(delta, delta))) / (node->length * 0.5f)) * 0.5f;
        f32 position;
        if (distance < 0.0f)
            position = node->time + offset;
        else
            position = node->time - offset;
        u32 place = fptoui(position);
        if (place < ((Nodes &)self->segments).size() - 1) {
            Node *from = ((Nodes &)self->segments).at(place);
            Node *to = ((Nodes &)self->segments).at(place + 1);
            drawDebugSphere(from->center, pack(0.0f, 1.0f, 0.0f, 1.0f), 10.0f);
            drawDebugSphere(to->center, pack(0.0f, 1.0f, 0.0f, 1.0f), 10.0f);
            Vec step = __builtin_mips5900_vsub(15, to->center, from->center, to->center);
            Vec push = __builtin_mips5900_vmulf(15, step, self->settings.force, step);
            if (getPlayer()) {
                Entity *player = getPlayer();
                ForcePart *force = (ForcePart *)player->query((u128)D_00718440);
                s128 start = getPlayerPosition();
                s128 finish = getPlayerPosition();
                Vec arrow = normalize(push);
                arrow = __builtin_mips5900_vmulf(15, arrow, 10.0f, arrow);
                drawDebugArrow(start, __builtin_mips5900_vadd(15, (Vec)finish, arrow, arrow),
                              pack(1.0f, 0.0f, 0.0f, 1.0f), pack(3.0f, 3.0f, 3.0f, 1.0f));
                Matrix m = translation(push);
                if (force_isPlayerNotRiding())
                    force->push(&m, 2);
            }
        }
    }
    vector_free_ForceSegment(nearest._M_start, nearest._M_end_of_storage - nearest._M_start);
}
