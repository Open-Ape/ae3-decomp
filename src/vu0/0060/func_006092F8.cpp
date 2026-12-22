/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
struct Name {
    u128 lo, hi;
};
struct Matrix { u128 x, y, z, w; };
struct Entry { u128 pos, dir, scale; Matrix matrix; };

/* matching device: vf0 supplies the constant W unit vector. */
register Vec basis asm("vf0");

static inline void identity(Matrix &m)
{
    u128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((u128)basis));
    u128 y = m2c_ee_pcpyud(w, 0);
    u128 x = m2c_ee_prot3w(y);
    u128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.w = w;
    m.x = x;
    m.z = z;
}

static inline int Equal(u128 a, u128 b)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    int result;
    /* matching device: reduce the packed mask in a general purpose register. */
    asm("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

struct Model;
struct Self;
struct Settings {
    Name first, second, start, end, model;
    u8 pad[8];
    bool explicitPoints;
    u128 a, b;
    u8 padD0[0x30];
    bool effect;
    u8 pad101[0x13];
    bool special;
};
struct Segment {
    u8 pad[0x30];
    Entry first, second;
    u128 origin;
    Segment *next;
};
struct Point {
    Self *owner;
    Point *next;
    int index;
    Vec pos, dir;
    bool ready;
    Vec initial;
    inline void move(Vec to, f32 scale);
};
extern "C" {
extern const char D_0071C218[];
void _ZSt20__throw_out_of_rangePKc(const char *);
}
template <class T> struct List {
    T **begin, **end, **limit;
};
struct Listener {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    union { f32 delay; bool flag; };
    bool active;
};
struct Target {
    void (**vt)(Target *, Entry *);
    Entry entry, other;
};
struct Self {
    const char *vt;
    u8 pad[0x5C];
    Settings settings;
    Entry start, end;
    List<Segment> segments;
    List<Point> points;
    f32 step, length;
    void *manager;
    const char *vt2;
    bool active;
    s32 first, second;
    f32 time;
    bool running, paused;
    Self *owner;
    Matrix transform;
    bool done;
    f32 timer;
    bool playing;
    Target target;
    u8 data[0xD0];
    u8 sub[8];
    bool hidden;
    const char *vt3;
    Self *parent;
    s32 count;
    bool a, b, c;
    Model *model;
    bool d, e;
    f32 elapsed;
    s32 frame;
    Segment *&segmentAt(u32 index)
    {
        if (index >= (u32)(segments.end - segments.begin))
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return segments.begin[index];
    }
    Point *&pointAt(u32 index)
    {
        if (index >= (u32)(points.end - points.begin))
            _ZSt20__throw_out_of_rangePKc(D_0071C218);
        return points.begin[index];
    }
    bool noModel() { return Equal(settings.model.lo, 0) && Equal(settings.model.hi, 0); }
};

/* matching device: these prototypes use the local types; some differ from the matched definitions: 0027F8CC (pointers
   instead of references), 0028197C (pointer result) and 0060A1C0 (pointer second argument). */
extern "C" {
extern const char D_0071C210[], D_006B6A58[], D_006B6B48[], D_006B6810[], D_006B67F8[],
                  D_006B6A90[], D_0071C220[], D_006B6AD8[], D_0071C230[],
                  D_006B6B10[], D_0071C248[], D_006B6AA0[];
extern const Name D_0071C150, D_0071C170, D_0071C190, D_0071C1B0, D_0071C1D0, D_0071C1F0;
void func_0020AE70(Self *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void func_0037A6DC(f32 *, f32);
void func_00441F40(Matrix *);
void func_00379B9C(Entry *, const Name &, s32);
Matrix *func_0037A1CC(Entry *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
Model *func_0027F8CC(void *, const Name *, Matrix *, s32);
void func_0035AB88(Name *, const char *);
void func_00378100(Listener *, const Name &);
void func_00378820(void *, Listener *);
void func_0060A0E0(void *);
void func_0037D5C0(void *);
void func_00497B20(void *, const Name &, u128);
f32 func_004748AC(Vec, Vec);
void func_0060A1C0(Segment *, Self *, s32);
void func_00609BF8(List<Segment> *, Segment **);
void func_00609C50(List<Point> *, Point **);
Vec func_0044C3C8(Vec, f32);
void func_00378A9C(void *, Self *);
void func_0037D820(void *, const Name &);
}

inline void Point::move(Vec to, f32 scale)
{
    if (!owner->hidden) {
        pos = func_0044C3C8(to, scale);
        if (!ready) {
            initial = pos;
            ready = true;
        }
    }
}

static inline u128 point(u128 v)
{
    u128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, v));
    return m2c_ee_pcpyld(zw, v);
}

extern "C" void func_006092F8(Self *self, const Settings *settings)
{
    /* matching device: an unused name keeps the retail stack layout. */
    Name spare;
    Entry first;
    Name key;
    Entry second;
    Entry result;
    Matrix temp;
    Segment *segment;
    Point *node;
    func_0020AE70(self, D_0071C210, 0x4E0, &settings->second, 5);
    self->vt = D_006B6A58;
    self->settings = *settings;
    func_00379864(&self->start);
    func_00379864(&self->end);
    self->segments.begin = 0;
    self->segments.end = 0;
    self->segments.limit = 0;
    self->points.begin = 0;
    self->points.end = 0;
    self->points.limit = 0;
    self->vt2 = D_006B6B48;
    self->active = false;
    self->second = 9;
    self->first = 9;
    f32 zero = 0;
    self->time = zero;
    self->running = false;
    self->owner = self;
    self->paused = false;
    func_00441F40(&self->transform);
    self->done = false;
    func_0037A6DC(&self->timer, zero);
    self->playing = false;
    self->target.vt = (void (**)(Target *, Entry *))D_006B6810;
    func_00379864(&self->target.entry);
    self->target.vt = (void (**)(Target *, Entry *))D_006B67F8;
    func_00379864(&self->target.other);
    func_0060A0E0(self->data);
    func_0037D5C0(self->sub);
    self->hidden = false;
    self->vt3 = D_006B6A90;
    self->parent = self;
    self->count = 0;
    self->a = false;
    self->b = false;
    self->c = false;
    self->model = 0;
    self->d = false;
    self->e = false;
    self->elapsed = 0;
    self->frame = 0;
    if (!self->settings.explicitPoints) {
        key = self->settings.start;
        func_00379B9C(&first, key, 1);
        self->start = first;
        key = self->settings.end;
        func_00379B9C(&first, key, 1);
        self->end = first;
    } else {
        self->start.pos = self->settings.a = point(self->settings.a);
        self->end.pos = self->settings.b = point(self->settings.b);
    }
    key = D_0071C150;
    func_00497B20(self->data, key, self->start.pos);
    key = D_0071C170;
    func_00497B20(self->data, key, self->end.pos);
    func_00379864(&first);
    func_00379864(&second);
    key = self->settings.start;
    func_00379B9C(&result, key, 1);
    first = result;
    key = self->settings.end;
    func_00379B9C(&result, key, 1);
    second = result;
    key = D_0071C190;
    func_00497B20(self->data, key, first.pos);
    key = D_0071C1B0;
    func_00497B20(self->data, key, second.pos);
    u128 pos = self->start.pos;
    result = self->target.entry;
    result.pos = pos;
    void (**vt)(Target *, Entry *) = self->target.vt;
    vt[0](&self->target, &result);
    self->step = 7;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)self->start.pos, (Vec)self->end.pos, basis);
    self->length = __builtin_sqrtf(func_004748AC(delta, delta));

    int i = 0;
    for (f32 distance = 0; distance < self->length; distance += self->step, ++i) {
        Segment *part = (Segment *)::operator new(sizeof(Segment));
        func_0060A1C0(part, self, i);
        /* matching device: copy the entry through locals, last row first, to keep the store order. */
        u128 place = m2c_ee_vec4_bits(0, 0, distance, 1);
        u128 dir = part->first.dir;
        u128 scale = part->first.scale;
        u128 qx = part->first.matrix.x;
        u128 qy = part->first.matrix.y;
        u128 qz = part->first.matrix.z;
        u128 qw = part->first.matrix.w;
        part->second.matrix.w = qw;
        part->second.dir = dir;
        part->second.scale = scale;
        part->second.matrix.x = qx;
        part->second.matrix.y = qy;
        part->second.matrix.z = qz;
        segment = part;
        part->origin = place;
        part->first.pos = place;
        part->second.pos = place;
        func_00609BF8(&self->segments, &segment);
        if (i > 0)
            self->segmentAt(i - 1)->next = segment;
        Point *made = (Point *)::operator new(sizeof(Point));
        made->owner = self;
        made->next = 0;
        made->index = i;
        /* matching device: 128-bit integer stores keep the three vectors after the plain fields. */
        *(s128 *)&made->pos = (s128)basis;
        *(s128 *)&made->dir = (s128)basis;
        made->ready = false;
        *(s128 *)&made->initial = (s128)basis;
        node = made;
        func_00609C50(&self->points, &node);
        if (i > 0)
            self->pointAt(i - 1)->next = node;
        if (i == 0) {
            Point *current = node;
            f32 one = 1.0f;
            Vec off = (Vec)m2c_ee_vec4_bits(0, distance, 0, one);
            current->move(__builtin_mips5900_vadd(15, (Vec)self->start.pos, off, basis), one);
        } else {
            Point *current = node;
            Vec off = (Vec)m2c_ee_vec4_bits(distance * 0.1f, distance, 0, 1.0f);
            /* matching device: name the scale after the offset so that its load follows the offset math. */
            f32 one = 1.0f;
            current->move(__builtin_mips5900_vadd(15, (Vec)self->start.pos, off, basis), one);
        }
    }
    void *manager = ::operator new(4);
    func_00378A9C(manager, self);
    self->manager = manager;
    Listener *listener;
    if (self->settings.special) {
        listener = (Listener *)::operator new(0x40);
        func_0035AB88(&key, D_0071C220);
        func_00378100(listener, key);
        listener->vt = D_006B6AD8;
        func_00378820(self->manager, listener);
    } else if (!self->settings.explicitPoints) {
        listener = (Listener *)::operator new(0x50);
        func_0035AB88(&key, D_0071C230);
        func_00378100(listener, key);
        listener->vt = D_006B6B10;
        func_0037A6DC(&listener->timer, 0);
        listener->flag = false;
        func_00378820(self->manager, listener);
    } else {
        listener = (Listener *)::operator new(0x50);
        func_0035AB88(&key, D_0071C248);
        func_00378100(listener, key);
        listener->vt = D_006B6AA0;
        func_0037A6DC(&listener->timer, 0);
        func_0037A6DC(&listener->delay, 0);
        listener->active = false;
        func_00378820(self->manager, listener);
    }
    func_00441F40(&temp);
    identity(temp);
    /* matching device: the entry buffer is reused for the matrix without a union, which would order its stores. */
    Matrix &copy = *(Matrix *)&result;
    copy = temp;
    self->transform = copy;
    if (self->settings.effect) {
        key = D_0071C1D0;
        func_0037D820(self->sub, key);
    }
    const Name *model = &self->settings.model;
    if (!self->noModel()) {
        Matrix *matrix = func_0037A1CC(&self->start);
        void *registry = func_00281870();
        key = D_0071C1F0;
        self->model = func_0027F8CC(func_0028197C(registry, key), model, matrix, 0);
    }
}
