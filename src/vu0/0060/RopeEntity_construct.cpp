/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix basis. */
#include "game/entity/RopeEntity.h"
#include "m2c_ee_packed.h"

/* Field roles inferred from the name lookups and copies of the seven result quadwords. */
typedef float Vec __attribute__((vector_size(16)));
typedef simd::Octaword Name;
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

typedef RopeEntitySettings Settings;
struct RopeEntitySegment {
    u8 pad[0x30];
    Entry first, second;
    u128 origin;
    RopeEntitySegment *next;
};
struct RopeEntityPoint {
    RopeEntity *owner;
    RopeEntityPoint *next;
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
struct State {
    const char *vt;
    u8 pad[0x3C];
    f32 timer;
    union { f32 delay; bool flag; };
    bool active;
};
struct Posture {
    void (**vt)(Posture *, Entry *);
    Entry entry, other;
};
static inline RopeEntitySegment *&segmentAt(RopeEntity *self, u32 index)
{
    if (index >= (u32)(self->segments.end - self->segments.begin))
        _ZSt20__throw_out_of_rangePKc(D_0071C218);
    return self->segments.begin[index];
}
static inline RopeEntityPoint *&pointAt(RopeEntity *self, u32 index)
{
    if (index >= (u32)(self->points.end - self->points.begin))
        _ZSt20__throw_out_of_rangePKc(D_0071C218);
    return self->points.begin[index];
}
static inline bool noModel(RopeEntity *self)
{
    return Equal(self->settings.model.lo, 0) && Equal(self->settings.model.hi, 0);
}

/* matching device: these prototypes use the local types; some differ from the matched definitions: 0027F8CC (pointers
   instead of references), 0028197C (pointer result) and 0060A1C0 (pointer second argument). */
extern "C" {
extern const char D_0071C210[], RopeEntity_vtable[], D_006B6B48[], D_006B6810[], D_006B67F8[],
                  D_006B6A90[], D_0071C220[], VIdleState_006B6AD8_vtable[], D_0071C230[],
                  VWaitingForTouchState_006B6B10_vtable[], D_0071C248[], VThrowingState_vtable[];
extern const Name D_0071C150, D_0071C170, D_0071C190, D_0071C1B0, D_0071C1D0, D_0071C1F0;
void Entity_construct_base(RopeEntity *, const char *, s32, const void *, s32);
void func_00379864(Entry *);
void Timer_set(f32 *, f32);
void func_00441F40(Matrix *);
void func_00379B9C(Entry *, const Name &, s32);
Matrix *func_0037A1CC(Entry *);
void *func_00281870();
void *func_0028197C(void *, const Name &);
Model *func_0027F8CC(void *, const Name *, Matrix *, s32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(State *, const Name &);
void EntityStateMachine_change(void *, State *);
void func_0060A0E0(void *);
void func_0037D5C0(void *);
void func_00497B20(void *, const Name &, u128);
f32 func_004748AC(Vec, Vec);
void func_0060A1C0(RopeEntitySegment *, RopeEntity *, s32);
void func_00609BF8(RopeEntitySegments *, RopeEntitySegment **);
void func_00609C50(RopeEntityPoints *, RopeEntityPoint **);
Vec func_0044C3C8(Vec, f32);
void func_00378A9C(void *, RopeEntity *);
void MessagePipe_send(void *, const Name &);
}

inline void RopeEntityPoint::move(Vec to, f32 scale)
{
    if (!owner->ending) {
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

extern "C" void RopeEntity_construct(RopeEntity *self, const Settings *settings)
{
    /* matching device: an unused name keeps the retail stack layout. */
    Name spare;
    Entry first;
    Name key;
    Entry second;
    Entry result;
    Matrix temp;
    RopeEntitySegment *segment;
    RopeEntityPoint *node;
    Entity_construct_base(self, D_0071C210, 0x4E0, &settings->name, 5);
    *(const char **)self = RopeEntity_vtable;
    self->settings = *settings;
    func_00379864((Entry *)&self->start);
    func_00379864((Entry *)&self->end);
    self->segments.begin = 0;
    self->segments.end = 0;
    self->segments.limit = 0;
    self->points.begin = 0;
    self->points.end = 0;
    self->points.limit = 0;
    self->trigger.vtable = D_006B6B48;
    self->trigger.on = false;
    self->trigger.f0C = 9;
    self->trigger.f08 = 9;
    f32 zero = 0;
    self->trigger.time = zero;
    self->trigger.next = false;
    self->owner = self;
    self->trigger.locked = false;
    func_00441F40((Matrix *)self->playerMatrix);
    self->started = false;
    Timer_set(&self->touchTime, zero);
    self->kicked = false;
    ((Posture &)self->posture).vt = (void (**)(Posture *, Entry *))D_006B6810;
    func_00379864(&((Posture &)self->posture).entry);
    ((Posture &)self->posture).vt = (void (**)(Posture *, Entry *))D_006B67F8;
    func_00379864(&((Posture &)self->posture).other);
    func_0060A0E0(self->vectorMap);
    func_0037D5C0(self->messages);
    self->ending = false;
    self->trapRender = D_006B6A90;
    self->trapOwner = self;
    self->frames = 0;
    self->playerNear = false;
    self->playerAround = false;
    self->wasAround = false;
    self->model = 0;
    self->f4D0 = false;
    self->modelHidden = false;
    self->endTime = 0;
    self->touchedSegment = 0;
    if (!self->settings.runtime) {
        key = self->settings.start;
        func_00379B9C(&first, key, 1);
        (Entry &)self->start = first;
        key = self->settings.end;
        func_00379B9C(&first, key, 1);
        (Entry &)self->end = first;
    } else {
        ((Entry &)self->start).pos = (u128 &)self->settings.startPoint = point((u128 &)self->settings.startPoint);
        ((Entry &)self->end).pos = (u128 &)self->settings.endPoint = point((u128 &)self->settings.endPoint);
    }
    key = D_0071C150;
    func_00497B20(self->vectorMap, key, ((Entry &)self->start).pos);
    key = D_0071C170;
    func_00497B20(self->vectorMap, key, ((Entry &)self->end).pos);
    func_00379864(&first);
    func_00379864(&second);
    key = self->settings.start;
    func_00379B9C(&result, key, 1);
    first = result;
    key = self->settings.end;
    func_00379B9C(&result, key, 1);
    second = result;
    key = D_0071C190;
    func_00497B20(self->vectorMap, key, first.pos);
    key = D_0071C1B0;
    func_00497B20(self->vectorMap, key, second.pos);
    u128 pos = ((Entry &)self->start).pos;
    result = ((Posture &)self->posture).entry;
    result.pos = pos;
    void (**vt)(Posture *, Entry *) = ((Posture &)self->posture).vt;
    vt[0]((Posture *)&self->posture, &result);
    self->step = 7;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)((Entry &)self->start).pos, (Vec)((Entry &)self->end).pos, basis);
    self->length = __builtin_sqrtf(func_004748AC(delta, delta));

    int i = 0;
    for (f32 distance = 0; distance < self->length; distance += self->step, ++i) {
        RopeEntitySegment *part = (RopeEntitySegment *)::operator new(sizeof(RopeEntitySegment));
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
            segmentAt(self, i - 1)->next = segment;
        RopeEntityPoint *made = (RopeEntityPoint *)::operator new(sizeof(RopeEntityPoint));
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
            pointAt(self, i - 1)->next = node;
        if (i == 0) {
            RopeEntityPoint *current = node;
            f32 one = 1.0f;
            Vec off = (Vec)m2c_ee_vec4_bits(0, distance, 0, one);
            current->move(__builtin_mips5900_vadd(15, (Vec)((Entry &)self->start).pos, off, basis), one);
        } else {
            RopeEntityPoint *current = node;
            Vec off = (Vec)m2c_ee_vec4_bits(distance * 0.1f, distance, 0, 1.0f);
            /* matching device: name the scale after the offset so that its load follows the offset math. */
            f32 one = 1.0f;
            current->move(__builtin_mips5900_vadd(15, (Vec)((Entry &)self->start).pos, off, basis), one);
        }
    }
    void *manager = ::operator new(4);
    func_00378A9C(manager, self);
    self->states = manager;
    State *listener;
    if (self->settings.idle) {
        listener = (State *)::operator new(0x40);
        Octaword_fromText(&key, D_0071C220);
        EntityState_construct_base(listener, key);
        listener->vt = VIdleState_006B6AD8_vtable;
        EntityStateMachine_change(self->states, listener);
    } else if (!self->settings.runtime) {
        listener = (State *)::operator new(0x50);
        Octaword_fromText(&key, D_0071C230);
        EntityState_construct_base(listener, key);
        listener->vt = VWaitingForTouchState_006B6B10_vtable;
        Timer_set(&listener->timer, 0);
        listener->flag = false;
        EntityStateMachine_change(self->states, listener);
    } else {
        listener = (State *)::operator new(0x50);
        Octaword_fromText(&key, D_0071C248);
        EntityState_construct_base(listener, key);
        listener->vt = VThrowingState_vtable;
        Timer_set(&listener->timer, 0);
        Timer_set(&listener->delay, 0);
        listener->active = false;
        EntityStateMachine_change(self->states, listener);
    }
    func_00441F40(&temp);
    identity(temp);
    /* matching device: the entry buffer is reused for the matrix without a union, which would order its stores. */
    Matrix &copy = *(Matrix *)&result;
    copy = temp;
    *(Matrix *)self->playerMatrix = copy;
    if (self->settings.kickAtOnce) {
        key = D_0071C1D0;
        MessagePipe_send(self->messages, key);
    }
    const Name *model = &self->settings.model;
    if (!noModel(self)) {
        Matrix *matrix = func_0037A1CC((Entry *)&self->start);
        void *registry = func_00281870();
        key = D_0071C1F0;
        self->model = func_0027F8CC(func_0028197C(registry, key), model, matrix, 0);
    }
}
