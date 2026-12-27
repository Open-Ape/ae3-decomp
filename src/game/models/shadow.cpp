/*
 * Shadows on the ground (shadow.h).
 *
 * How a spot is drawn. Flat: the texture on a square that lies just above the ground. Otherwise a box around the spot first
 * marks the pixels whose ground lies inside the box, in the alpha channel of the picture (0 everywhere on the box, then 1 on
 * the faces that turn towards the camera, then 0 again on those that turn away); the square then darkens only these. So the
 * shadow does not hang over the edge of a platform.
 */
#include "game/models/shadow.h"
#include "m2c_ee_packed.h"

typedef simd::Floats Vec;
typedef ShadowWords Words;
typedef long long Pair __attribute__((vector_size(16)));
/* vf0 always holds (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Vectors whose components are read and written one by one. */
extern "C" {
u128 simd_Vector_with(u128, s32, f32);     /* the vector with one component replaced */
f32 simd_Vector_get(Vec, s32);            /* a component of a vector */
}

struct Vec4;

/* A lane reference: the source writes v[i] and reads or stores it as a float. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    f32 get() const;
    void operator=(f32 value) const;
    void operator=(const ElemRef &o) const;
};

struct Vec4 {
    Vec v;
    Vec4() {}
    Vec4(Vec a) : v(a) {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
    u128 &wide() { return *(u128 *)&v; }
    const u128 &wide() const { return *(const u128 *)&v; }
};

static inline f32 low(u128 v)
{
    f32 f;
    /* matching device: extract the low word without converting its float bits. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Lane read with the shift amount taken from the lane number. */
static inline f32 lane(u128 v, s32 i)
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    return low(t);
}

static inline u128 withLane(u128 v, s32 i, f32 value)
{
    u128 mask = 0xFFFFFFFF;
    Pair word;
    /* matching device: take just the low word of the float. */
    __asm__("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and mask into the same lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - i * 4));
    Pair keep = __builtin_mips5900_pnor((Pair)mask, (Pair)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)v, keep), word);
}

inline f32 ElemRef::get() const { return lane((u128)p->v, i); }
inline ElemRef::operator f32() const { return simd_Vector_get(p->v, i); }
inline void ElemRef::operator=(f32 value) const { p->v = (Vec)simd_Vector_with(p->wide(), i, value); }
inline void ElemRef::operator=(const ElemRef &o) const { *this = (f32)o; }

static inline f32 getW(Words v)
{
    return low((u128)__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0)));
}
static inline f32 getY(Words v) { return low((u128)__builtin_mips5900_prot3w(v)); }

static inline Words withY(Words v, f32 y)
{
    Pair xy;
    /* matching device: interleave Y with the old X lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Words)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), xy);
}

/* Pack four float bit patterns, X and Y first. */
static inline s128 wideBits(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Words bits(f32 x, f32 y, f32 z, f32 w) { return (Words)wideBits(x, y, z, w); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Words raised(Words v, f32 k) { return withY(v, getY(v) + k); }

static inline Vec dot3(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(low((u128)(Words)dot3(v))); }

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

/* The same operation with the result kept in the register of the input. */
static inline Vec normalizeSame(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline f32 mix(f32 a, f32 b, f32 t) { return a + (b - a) * t; }

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

struct ShadowPlace {
    Vec4 x, y, z, w;
    ShadowPlace() throw();
    ShadowPlace(Vec a, Vec b, Vec c, Vec d) : x(a), y(b), z(c), w(d) {}
    void operator=(const ShadowPlace &m)
    {
        x.wide() = m.x.wide();
        y.wide() = m.y.wide();
        z.wide() = m.z.wide();
        w.wide() = m.w.wide();
    }
    ShadowPlace(const ShadowPlace &m)
    {
        x.wide() = m.x.wide();
        y.wide() = m.y.wide();
        z.wide() = m.z.wide();
        w.v = m.w.v;
    }
    /* Copies a result with four quadword moves. */
    explicit ShadowPlace(const ShadowPlace *m)
    {
        x.wide() = m->x.wide();
        y.wide() = m->y.wide();
        z.wide() = m->z.wide();
        w.wide() = m->w.wide();
    }
    Vec4 &operator[](s32 i) { return (&x)[i]; }
    void diagonal(Vec s)
    {
        Vec Z = __builtin_mips5900_vsub(11, s, s, s);
        Vec X = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        Vec one = unit;
        x.v = X;
        y.v = s;
        z.v = Z;
        w.v = one;
    }
};

/* What a ray meets first. position.w: how far along the ray, 0 to 1. */
struct GroundHit {
    Vec4 position;
    Words normal;
    u8 pad[0xC];
    u8 hit;
};

/* Surfaces found near a point. */
/* matching device: the alignment gives the pair an integer mode, as in the retail frame. */
struct Contacts {
    u8 *items;
    s32 count;
} __attribute__((aligned(8)));

/* A matrix that is copied as four quadwords. */
struct PlainMatrix {
    u128 row[4];
};

/* A request of an object for this frame. */
enum RequestKind { REQUEST_NONE = 0, REQUEST_AT = 1, REQUEST_ALONG_RAY = 2, REQUEST_BELOW = 3, REQUEST_UNDER_LINE = 4 };

struct ShadowRequest {
    s32 kind;                   /* RequestKind */
    f32 size;                   /* the width of a stretched shadow */
    f32 depth;                  /* how far down the ground is looked for */
    Entity *owner;
    f32 nearAlpha;              /* directly above the ground, or at the start of the ray */
    f32 farAlpha;               /* with the ground at the end */
    u128 from, to;              /* 0x20 */
    PlainMatrix place;          /* 0x40 */
    s32 texture;                /* 0x80 */

    ShadowRequest();
};

/* A spot on the ground, to be drawn at the end of the frame. */
struct Spot {
    u8 used;
    s32 texture;                /* ShadowTexture */
    f32 alpha;
    ShadowPlace place;                /* 0x10: from a square of 2 x 2 into the world */

    void put(const ShadowPlace &m)
    {
        place.x.wide() = m.x.wide();
        place.y.wide() = m.y.wide();
        place.z.wide() = m.z.wide();
        place.w.wide() = m.w.wide();
    }
    void set(s32 texture_, f32 alpha_, const ShadowPlace &m)
    {
        texture = texture_;
        alpha = alpha_;
        put(m);
    }
    void setLast(s32 texture_, f32 alpha_, const ShadowPlace &m)
    {
        texture = texture_;
        alpha = alpha_;
        /* matching device: finish the scalar fields before the matrix. */
        asm("" : : : "memory");
        put(m);
    }
};

struct Camera;

extern "C" {
extern Camera *D_0064943C;                              /* the camera of the picture */
extern s32 shadow_texture;
extern f32 shadow_clipFar;
extern u8 shadow_isFlat, shadow_isOff;
extern ShadowRequest shadow_requests[128];
extern s32 shadow_requestCount, shadow_spotCount;
extern bool shadow_hadTooManyRequests, shadow_hadTooManySpots;
extern Spot shadow_spots[64];

Entity *getPlayer();
Vec *SceneCamera_getPosition(Camera *);                           /* its position */
/* Looks along a line for the ground. The shape of owner does not count. */
void LineHit_construct(GroundHit *, u128 from, Vec to, Entity *owner, s32, s32);
void NearWalls_construct(Contacts *, u128 position, s32, s32, s32, f32 radius);
ShadowPlace *Matrix_makeView(ShadowPlace *out, u128 eye, Words target, Words up);
f32 Vector_dot(Vec, Vec);                            /* the dot product */

void ShadowRequest_construct(ShadowRequest *) throw();
void shadow_clearRequests();
void shadow_placeAt(const Matrix *place, f32 size, f32 alpha, s32 texture);
void shadow_placeBelow(Words position, f32 size, f32 depth, Entity *owner, s32 texture);
void shadow_placeAlongRay(Words from, Words to, f32 nearAlpha, f32 farAlpha, Entity *owner, s32 texture);
void shadow_placeUnderLine(Words from, Words to, f32 depth, f32 width, f32 nearAlpha, f32 farAlpha, Entity *owner, s32 texture);
u64 *shadow_setMode(u64 *packet, s32 mode);
u64 *dmaPacket_addGsRegister(u64 *packet, u64 reg, u64 value);     /* sets a register of the GS */
}

/* matching device: the same call with the end point passed as an integer quadword. */
namespace quadword {
extern "C" void LineHit_construct(GroundHit *, u128, Words, Entity *, s32, s32);
}

/* A translation: packed words for the basis, VU lanes for the position. */
struct Rows {
    Words x, y, z;
    Vec w;
    Rows() { Matrix_construct(this); }
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline Rows translation(u128 t)
{
    Rows m;
    /* The two masked moves write all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(u128)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (Words)r1;
    m.z = r2;
    return Rows(m);
}

static inline u128 flat(Vec v)
{
    s128 row = (s128)v;
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(0.0f, row));
    return (u128)m2c_ee_pcpyld(zw, row);
}

static inline ShadowPlace scaling(u128 s)
{
    ShadowPlace m;
    m.diagonal((Vec)s);
    return ShadowPlace(m.x.v, m.y.v, m.z.v, m.w.v);
}

static inline ShadowPlace lookAt(Words eye, Words target, Words up)
{
    ShadowPlace m;
    return ShadowPlace(Matrix_makeView(&m, (u128)eye, target, up));
}

static inline ShadowPlace lookAt(u128 eye, Words target, Words up)
{
    ShadowPlace m;
    return ShadowPlace(Matrix_makeView(&m, eye, target, up));
}

static inline ShadowPlace inverse(const ShadowPlace &a)
{
    ShadowPlace m;
    return ShadowPlace((const ShadowPlace *)Matrix_invert((Matrix *)&m, (const Matrix *)&a));
}

static inline ShadowPlace operator*(const ShadowPlace &a, const ShadowPlace &b)
{
    ShadowPlace m;
    Matrix_multiply((Matrix *)&m, (const Matrix *)&a, (const Matrix *)&b);
    return m;
}

static inline ShadowPlace operator*(const Rows &a, const ShadowPlace &b)
{
    ShadowPlace m;
    Matrix_multiply((Matrix *)&m, (const Matrix *)&a, (const Matrix *)&b);
    return m;
}

static inline bool tooFar(Words position)
{
    Vec d = sub(*SceneCamera_getPosition(D_0064943C), (Vec)position);
    return Vector_dot(d, d) > shadow_clipFar * shadow_clipFar;
}

/* A matrix whose rows are read in the order of retail. */
struct RowsMatrix {
    u128 x, y, z, w;
    RowsMatrix() { Matrix_construct(this); }
    RowsMatrix(const RowsMatrix &o)
    {
        /* matching device: read order of the rows; it decides where the last load is scheduled. */
        u128 c = o.z, d = o.w, a = o.x, b = o.y;
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

static inline u128 packed(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 square(f32 x) { return x * x; }

static inline bool tooFar(const u128 &position, Camera *camera)
{
    Vec p = *SceneCamera_getPosition(camera);
    Vec d = __builtin_mips5900_vsub(15, p, (Vec)position, p);
    return Vector_dot(d, d) > square(shadow_clipFar);
}

static inline RowsMatrix scalingRows(u128 scale)
{
    RowsMatrix m;
    /* matching device: returning through a reference keeps the copy of the finished matrix. */
    RowsMatrix &r = m;
    Vec s = (Vec)scale;
    r.x = (u128)__builtin_mips5900_vsub(14, s, s, s);
    r.y = (u128)__builtin_mips5900_vsub(13, s, s, s);
    r.z = (u128)__builtin_mips5900_vsub(11, s, s, s);
    r.w = (u128)unit;
    return r;
}

static inline RowsMatrix operator*(const RowsMatrix &a, const RowsMatrix &b)
{
    RowsMatrix r;
    Matrix_multiply((Matrix *)&r, (const Matrix *)&a, (const Matrix *)&b);
    return r;
}

static inline void setSpot(Spot *spot, s32 texture, const RowsMatrix &place, f32 alpha)
{
    spot->texture = texture;
    spot->alpha = alpha;
    *(RowsMatrix *)&spot->place = place;
}

/* What shadow_setMode sets. "Marked": only where the alpha of the picture is 1. */
enum ShadowMode {
    MODE_END = -1,              /* the usual settings again */
    MODE_MARK = 0,              /* writes only the alpha of the picture */
    MODE_COLOR = 1,
    MODE_CLEAR = 2,             /* the same as MODE_MARK for the box with alpha 0 */
    MODE_LIGHTEN_MARKED = 3,
    MODE_DARKEN_MARKED = 4,
    MODE_DARKEN = 5,
    MODE_6 = 6
};

/* The clip test of the VU0: one bit for each side of the view volume that the point is outside of. */
static inline s32 clipFlags(simd::Floats v)
{
    s32 flags;
    asm volatile("vclipw.xyz %1,%1w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %0,$vi18" : "=r"(flags) : "j"(v));
    return flags;
}

inline ShadowRequest::ShadowRequest() { ShadowRequest_construct(this); }

/* matching device: the names of the static object and of its guard. */
asm("D_0073FBA0 = _ZGVZ17shadow_newRequestE5spare");

extern "C" {
/* The next free request. */
ShadowRequest *shadow_newRequest()
{
    if (shadow_requestCount >= 128) {
        shadow_hadTooManyRequests = true;
        /* What the caller fills in when the list is full. */
        static ShadowRequest spare asm("shadow_spareRequest");
        return &spare;
    }
    ShadowRequest *request = &shadow_requests[shadow_requestCount++];
    request->kind = REQUEST_NONE;
    return request;
}

/* The next free spot; 0 if all 64 are used. */
Spot *shadow_newSpot()
{
    if (shadow_spotCount >= 64) {
        shadow_hadTooManySpots = true;
        return 0;
    }
    Spot *spot = &shadow_spots[shadow_spotCount++];
    spot->texture = 0;
    spot->used = 1;
    return spot;
}

void shadow_addAt(const Matrix *place, f32 size, f32 alpha)
{
    PlainMatrix m = *(const PlainMatrix *)place;
    ShadowRequest *request = shadow_newRequest();
    request->size = size;
    request->nearAlpha = alpha;
    request->texture = shadow_texture;
    request->place = m;
    request->kind = REQUEST_AT;
}

void shadow_addBelow(u128 position, Entity *owner, f32 size, f32 depth)
{
    ShadowRequest *request = shadow_newRequest();
    request->texture = shadow_texture;
    request->from = position;
    request->depth = depth;
    request->size = size;
    request->owner = owner;
    request->kind = REQUEST_BELOW;
}

void shadow_addAlongRay(u128 from, u128 to, Entity *owner, f32 nearAlpha, f32 farAlpha)
{
    ShadowRequest *request = shadow_newRequest();
    request->from = from;
    request->texture = shadow_texture;
    request->to = to;
    request->nearAlpha = nearAlpha;
    request->farAlpha = farAlpha;
    request->owner = owner;
    request->kind = REQUEST_ALONG_RAY;
}

void shadow_addUnderLine(u128 from, u128 to, Entity *owner, bool isEven, f32 depth, f32 width, f32 alpha)
{
    ShadowRequest *request = shadow_newRequest();
    request->kind = REQUEST_UNDER_LINE;
    request->from = from;
    request->to = to;
    request->depth = depth;
    request->size = width;
    request->nearAlpha = alpha;
    if (isEven)
        request->farAlpha = alpha;
    else
        request->farAlpha = 0.0f;
    request->owner = owner;
    request->texture = shadow_texture;
}

/* The four functions that turn a request into a spot. They look for the ground, turn the square into its slope and scale it. */

void shadow_placeAt(const Matrix *place, f32 size, f32 alpha, s32 texture)
{
    /* matching device: the camera is read before the matrix is copied. */
    Camera *camera = D_0064943C;
    RowsMatrix m = *(const RowsMatrix *)place;
    if (tooFar(m.w, camera))
        return;
    Spot *spot = shadow_newSpot();
    if (spot)
        setSpot(spot, texture, m * scalingRows(packed(size, 1.0f, size, 0.0f)), alpha);
}

/* The search begins half a unit above the position. */
void shadow_placeBelow(Words position, f32 size, f32 depth, Entity *owner, s32 texture)
{
    if (getPlayer() != owner && tooFar(position))
        return;

    position = raised(position, 0.5f);
    Vec down = (Vec)bits(0.0f, -depth, 0.0f, 0.0f);
    GroundHit hit;
    LineHit_construct(&hit, (u128)position, add((Vec)position, down), owner, 0, 0);
    if (!hit.hit)
        return;
    Spot *spot = shadow_newSpot();
    if (!spot)
        return;

    ShadowPlace scale = scaling((u128)wideBits(size, 1.0f, size, 0.0f));
    ShadowPlace basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    u128 side = flat(normalize(cross(up, forward)));
    basis[0].wide() = side;
    u128 top = flat(normalize(up));
    basis[1].wide() = top;
    basis[2].wide() = flat(normalizeSame(cross((Vec)side, (Vec)top)));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, 1.0f);
    Rows moved = translation(hit.position.wide());
    spot->put(moved * basis * scale);
    spot->texture = texture;
    /* matching device: name the result early so that its slot comes before the copied point. */
    Contacts contacts;
    Contacts *found = &contacts;
    Vec4 point;
    point.wide() = hit.position.wide();
    spot->alpha = 1.0f - point[3].get();
    /* What it finds near the spot is not used. */
    NearWalls_construct(found, hit.position.wide(), 0, 0, 0, 1.0f);
    if (contacts.items)
        delete[] contacts.items;
}

void shadow_placeAlongRay(Words from, Words to, f32 nearAlpha, f32 farAlpha, Entity *owner, s32 texture)
{
    if (getPlayer() != owner && tooFar(from))
        return;

    Words start = raised(from, 0.5f);
    GroundHit hit;
    quadword::LineHit_construct(&hit, (u128)start, to, owner, 0, 0);
    if (!hit.hit)
        return;
    Spot *spot = shadow_newSpot();
    if (!spot)
        return;

    Vec4 point;
    point.wide() = hit.position.wide();
    f32 weight = point[3].get();
    f32 radius = mix(getW(start), getW(to), weight);
    ShadowPlace scale = scaling((u128)wideBits(radius, 1.0f, radius, 0.0f));
    ShadowPlace basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].v = side;
    up = normalize(up);
    basis[1].v = up;
    basis[2].v = normalizeSame(cross(side, up));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, 1.0f);
    f32 alpha = mix(nearAlpha, farAlpha, weight);
    Rows moved = translation(hit.position.wide());
    spot->set(texture, alpha, moved * basis * scale);
}

/* The ground is looked for below the middle of the line; if there is none, below its start and then below its end. */
void shadow_placeUnderLine(Words from, Words to, f32 depth, f32 width, f32 nearAlpha, f32 farAlpha, Entity *owner, s32 texture)
{
    if (getPlayer() != owner && tooFar(from))
        return;

    f32 half = 0.5f;
    Words start = raised(from, half);
    Words high = raised(to, half);
    /* matching device: hold the second end as an integer quadword. */
    u128 end = (u128)high;
    Vec mid = scaled(add((Vec)start, (Vec)end), half);
    Vec4 middle;
    middle.wide() = (u128)mid;
    f32 size = length(sub(mid, (Vec)end));
    Vec down = (Vec)m2c_ee_vec4_bits(0.0f, -depth, 0.0f, 0.0f);

    Vec4 floor;
    Words normal;
    f32 weight;
    GroundHit center, first, second;
    LineHit_construct(&center, (u128)mid, add(mid, down), owner, 0, 0);
    if (!center.hit) {
        LineHit_construct(&first, (u128)start, add((Vec)start, down), owner, 0, 0);
        if (!first.hit) {
            LineHit_construct(&second, (u128)end, add((Vec)end, down), owner, 0, 0);
            if (!second.hit)
                return;
            floor = second.position;
            Vec4 point = second.position;
            weight = point[3].get();
        } else {
            floor = first.position;
            Vec4 point = first.position;
            weight = point[3].get();
        }
        ElemRef x = floor[0];
        f32 value = middle[0];
        x.p->v = (Vec)withLane((u128)x.p->v, x.i, value);
        floor[2] = middle[2];
        normal = bits(0.0f, 1.0f, 0.0f, 0.0f);
    } else {
        floor = center.position;
        Vec4 point = center.position;
        weight = point[3].get();
        normal = center.normal;
    }

    Spot *spot = shadow_newSpot();
    if (!spot)
        return;
    ShadowPlace scale = scaling((u128)m2c_ee_vec4_bits(width, 1.0f, size, 0.0f));
    Vec zero = (Vec)bits(0.0f, 0.0f, 0.0f, 0.0f);
    ShadowPlace basis;
    Vec up = (Vec)normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].wide() = (u128)(Words)side;
    up = normalize(up);
    basis[1].wide() = (u128)(Words)up;
    basis[2].wide() = (u128)(Words)normalize(cross(side, up));
    basis[3].v = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    basis[0][3] = 0.0f;
    basis[1][3] = 0.0f;
    basis[2][3] = 0.0f;
    /* matching device: keep the weight in a float register. */
    asm("" : "+f"(weight));
    f32 alpha = nearAlpha + (farAlpha - nearAlpha) * weight;
    ShadowPlace world = inverse(lookAt((u128)middle.v, (Words)start, bits(0.0f, 1.0f, 0.0f, 0.0f)));
    world.w.wide() = floor.wide();
    world[3][3] = 1.0f;
    ShadowPlace placed = world;
    spot->setLast(texture, alpha, placed * basis * scale);
}

void shadow_start(s32 isFlat)
{
    shadow_clipFar = 400.0f;
    shadow_isFlat = isFlat;
    shadow_clearRequests();
}

void shadow_setClipFar(f32 distance)
{
    shadow_clipFar = distance;
}

void shadow_setTexture(s32 texture)
{
    shadow_texture = texture;
}

s32 shadow_getPlaceBelow(Words position, Matrix *out_, f32 *alpha, f32 depth)
{
    ShadowPlace *out = (ShadowPlace *)out_;
    Words start = raised(position, 0.5f);
    Vec down = (Vec)bits(0.0f, -depth, 0.0f, 0.0f);
    GroundHit hit;
    LineHit_construct(&hit, (u128)start, add((Vec)start, down), 0, 0, 0);
    if (!hit.hit)
        return 0;

    ShadowPlace basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].v = side;
    up = normalize(up);
    basis[1].v = up;
    basis[2].v = normalizeSame(cross(side, up));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, 1.0f);
    Rows moved = translation(hit.position.wide());
    *out = moved * basis;
    Vec4 point;
    point.wide() = hit.position.wide();
    *alpha = 1.0f - point[3].get();
    return 1;
}

s32 shadow_getPlaceUnderLine(Words from, Words to, Matrix *out_, f32 depth, f32 width)
{
    ShadowPlace *out = (ShadowPlace *)out_;
    f32 half = 0.5f;
    from = raised(from, half);
    to = raised(to, half);
    Vec offset = scaled(sub((Vec)from, (Vec)to), half);
    f32 one = 1.0f;
    f32 size = length(offset);
    Words mid = (Words)scaled(add((Vec)from, (Vec)to), half);
    Vec down = (Vec)bits(0.0f, -depth, 0.0f, 0.0f);
    GroundHit hit;
    LineHit_construct(&hit, (u128)from, add((Vec)from, down), 0, 0, 0);
    if (!hit.hit)
        return 0;

    ShadowPlace basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, one, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].v = side;
    up = normalize(up);
    basis[1].v = up;
    basis[2].v = normalizeSame(cross(side, up));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, one);
    ShadowPlace world = inverse(lookAt(mid, from, bits(0.0f, one, 0.0f, 0.0f)));
    Words center = withY(mid, getY((Words)hit.position.wide()));
    world.w.wide() = (u128)center;
    world[3][3] = one;
    ShadowPlace scale = scaling((u128)wideBits(width, one, size, 0.0f));
    ShadowPlace placed(&world);
    *out = placed * basis * scale;
    return 1;
}

void shadow_stop()
{
    shadow_clearRequests();
}

void shadow_setOff(s32 isOff)
{
    shadow_isOff = isOff;
}

void shadow_clearRequests()
{
    s32 i = 0;
    do {
        shadow_requests[i++].kind = REQUEST_NONE;
    } while (i < 128);
    shadow_requestCount = 0;
}
}

/* ---- Drawing ---- */

/* The frames that the library draws in keep their matrices as numbers. */
struct CameraMatrix { f32 m[4][4]; } __attribute__((aligned(16)));
struct MatrixCopy { f32 m[4][4]; } __attribute__((aligned(16)));

/* One row of the matrices that are multiplied for the drawing. */
struct Row {
    union {
        Words words;
        Pair halves;
    };
    Row() {}
};

struct WordsMatrix {
    Words row[4];
};

struct DrawMatrix {
    Row row[4];
    DrawMatrix();
    DrawMatrix(Words a, Words b, Words c, Words d);
};

static inline DrawMatrix operator*(const DrawMatrix &a, const DrawMatrix &b)
{
    DrawMatrix r;
    Matrix_multiply((Matrix *)&r, (const Matrix *)&a, (const Matrix *)&b);
    return r;
}

/* How the library finds a texture (GsState). */
struct TextureKey {
    f32 order;
    s32 *textures;
    u32 count;
    u32 unknown_0C[3];
};

struct TextureManager;
struct TextureEntry;
struct RenderCamera;
struct Render;

enum BoxSides { ALL_SIDES = 0, FRONT_SIDES = 1, BACK_SIDES = 2 };

extern "C" {
extern const char D_006EE238[], D_006EE240[], D_006EE248[], D_006EE258[];   /* "SHADOW0", "SHADOW", "shadow_default", "shadow_square" */
extern const s32 shadow_boxFaces[6][4];
extern DrawMatrix shadow_toView, shadow_toTexture, shadow_toWorld;

void profiler_beginSection(const char *name, u32 color);        /* begin and end of a part of the time display */
void profiler_endSection(const char *name);
s32 screen_isPictureDropped();
TextureManager *getTexDb();
s32 TexDb_findText(TextureManager *, const char *name);  /* the number of a texture; negative: not there */
s32 GsStateEntry_useTexture(TextureEntry *, s32);
void GsState_construct(TextureKey *);
u64 *dmaPacket_addTextureSettings(u64 *packet, s32);
u64 *dmaPacket_addCameraCall(u64 *packet, Render *);
u64 *dmaPacket_addPlainTriangleStrip(u64 *packet, const void *matrix, s32 count, const void *uv, const void *color, const void *positions, s32);
s32 RenderContext_useState(Render *, TextureEntry *);
RenderCamera *RenderContext_getCamera(Render *);
u32 RenderContext_beginPacket(Render *, f32);                       /* the place for a packet */
/* matching device: the packet end is passed as a pointer here; the definition takes the address as an s32. */
void RenderContext_endPacket(Render *, u64 *);
TextureEntry *RenderContext_getState(Render *, TextureKey *);
const CameraMatrix *I3dPreparedCamera_getWorldToView(RenderCamera *);      /* from the world to the camera */
const CameraMatrix *I3dPreparedCamera_getViewToClip(RenderCamera *);
const CameraMatrix *I3dPreparedCamera_getClipToScreen(RenderCamera *);
}

/* A corner in a list of corners. */
struct Corner {
    u128 q;

    Corner() {}
    Corner(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    /* matching device: the last component arrives as raw float bits, already in a general register. */
    Corner(f32 x, f32 y, f32 z, s32 w)
    {
        u128 xy, zw;
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
};

struct Quad {
    Corner v0, v1, v2, v3;

    Quad() {}
    Quad(const Corner &a, const Corner &b, const Corner &c, const Corner &d)
    {
        v0 = a;
        v1 = b;
        v2 = c;
        v3 = d;
    }
    Corner *vertices() { return &v0; }
};

static inline s32 floatBits(f32 value)
{
    union {
        f32 f;
        s32 i;
    } u;
    u.f = value;
    return u.i;
}

static inline u64 *drawQuad(u64 *packet, const PlainMatrix &matrix, s32 count, Quad &uv, Corner &color, Quad &position)
{
    return dmaPacket_addPlainTriangleStrip(packet, &matrix, count, uv.vertices(), &color, position.vertices(), 0);
}

struct Quadword { u128 v; };

static inline Quadword vec4(f32 x, f32 y, f32 z, f32 w)
{
    Quadword r;
    r.v = m2c_ee_vec4_bits(x, y, z, w);
    return r;
}

static inline Quadword corner(f32 x, f32 y, f32 z) { return vec4(x, y, z, 1.0f); }

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return low((u128)d);
}

/* matching device: give the guard byte of the static table its address name. */
asm("D_0073FC40 = _ZGVZ14shadow_drawBoxE7corners");

static inline MatrixCopy get(const CameraMatrix m) { return *(const MatrixCopy *)&m; }
static inline const DrawMatrix &asDraw(const MatrixCopy &m) { return *(const DrawMatrix *)&m; }

/* Sets the matrices of one spot. */
static inline void setMatrices(const DrawMatrix &half, const MatrixCopy &a, const MatrixCopy &b, const MatrixCopy &c, s32 i)
{
    shadow_toTexture = half * asDraw(b) * asDraw(a) * (const DrawMatrix &)shadow_spots[i].place;
    shadow_toView = asDraw(c) * asDraw(b) * asDraw(a) * (const DrawMatrix &)shadow_spots[i].place;
    shadow_toWorld = (const DrawMatrix &)shadow_spots[i].place;
}

extern "C" {
u64 *shadow_drawSpot(u64 *packet, f32 alpha);
u64 *shadow_drawBox(u64 *packet, s32 sides, s32 alpha);
void shadow_projectToScreen(simd::Floats *out, const simd::Floats *toView, const simd::Floats *point);
void shadow_project(simd::Floats *out, const simd::Floats *toView, const simd::Floats *point);

/* Called once in a frame by the stage or menu. render: the frame of the graphics library. */
void shadow_draw(Render *render)
{
    if (screen_isPictureDropped()) {
        shadow_requestCount = 0;
        shadow_spotCount = 0;
        return;
    }
    profiler_beginSection(D_006EE238, 0x80000080);
    if (shadow_isOff) {
        shadow_clearRequests();
        return;
    }
    for (s32 i = 0; i < 128; ++i) {
        ShadowRequest &r = shadow_requests[i];
        switch (r.kind) {
        case REQUEST_AT: {
            WordsMatrix place;
            Words x = (Words)r.place.row[0], y = (Words)r.place.row[1], z = (Words)r.place.row[2], w = (Words)r.place.row[3];
            f32 size = r.size;
            /* matching device: finish the four row loads and the scalar load before the first store. */
            asm("" : "+f"(size) : : "memory");
            place.row[0] = x;
            place.row[1] = y;
            place.row[2] = z;
            place.row[3] = w;
            shadow_placeAt((const Matrix *)&place, size, r.nearAlpha, r.texture);
            break;
        }
        case REQUEST_ALONG_RAY: {
            Words to = (Words)r.to;
            shadow_placeAlongRay((Words)r.from, to, r.nearAlpha, r.farAlpha, r.owner, r.texture);
            break;
        }
        case REQUEST_BELOW:
            shadow_placeBelow((Words)r.from, r.size, r.depth, r.owner, r.texture);
            break;
        case REQUEST_UNDER_LINE: {
            Words to = (Words)r.to;
            shadow_placeUnderLine((Words)r.from, to, r.depth, r.size, r.nearAlpha, r.farAlpha, r.owner, r.texture);
            break;
        }
        }
        r.kind = REQUEST_NONE;
    }
    shadow_requestCount = 0;
    RenderCamera *camera = RenderContext_getCamera(render);
    const CameraMatrix *a = I3dPreparedCamera_getWorldToView(camera);
    const CameraMatrix *b = I3dPreparedCamera_getViewToClip(camera);
    const CameraMatrix *c = I3dPreparedCamera_getClipToScreen(camera);
    if (!camera || !b || !a || !c) {
        profiler_endSection(D_006EE240);
        shadow_spotCount = 0;
        return;
    }
    MatrixCopy toCamera = get(*a);
    MatrixCopy second = get(*b);
    MatrixCopy third = get(*c);
    profiler_endSection(D_006EE238);
    profiler_beginSection(D_006EE240, 0x80000080);
    DrawMatrix half(bits(0.5f, 0.0f, 0.0f, 0.0f), bits(0.0f, 0.5f, 0.0f, 0.0f),
             bits(0.0f, 0.0f, 1.0f, 0.0f), bits(0.0f, 0.0f, 0.0f, 1.0f));
    for (s32 texture = 0; texture < 2; texture++) {
        TextureKey key;
        s32 id;
        if (texture == SHADOW_ROUND)
            id = TexDb_findText(getTexDb(), D_006EE248);
        else
            id = TexDb_findText(getTexDb(), D_006EE258);
        if (id < 0)
            id = 0;
        GsState_construct(&key);
        key.textures = &id;
        key.count = 1;
        key.order = 5000.0f;
        TextureEntry *entry = RenderContext_getState(render, &key);
        RenderContext_useState(render, entry);
        u64 *packet = dmaPacket_addCameraCall((u64 *)RenderContext_beginPacket(render, 0), render);
        packet = dmaPacket_addTextureSettings(packet, GsStateEntry_useTexture(entry, 0));
        packet = dmaPacket_addGsRegister(packet, 8, 0);
        if (shadow_isFlat) {
            for (s32 i = 0; i < shadow_spotCount; i++) {
                Spot &spot = shadow_spots[i];
                if (spot.texture != texture)
                    continue;
                setMatrices(half, toCamera, second, third, i);
                packet = shadow_drawSpot(shadow_setMode(packet, MODE_DARKEN), spot.alpha);
                packet = shadow_drawBox(shadow_setMode(packet, MODE_MARK), ALL_SIDES, 128);
            }
        } else {
            for (s32 i = 0; i < shadow_spotCount; i++) {
                Spot &spot = shadow_spots[i];
                if (spot.texture != texture)
                    continue;
                setMatrices(half, toCamera, second, third, i);
                packet = shadow_drawBox(shadow_setMode(packet, MODE_CLEAR), ALL_SIDES, 0);
                packet = shadow_drawBox(shadow_setMode(packet, MODE_MARK), FRONT_SIDES, 128);
                packet = shadow_drawBox(shadow_setMode(packet, MODE_MARK), BACK_SIDES, 0);
                packet = shadow_drawSpot(shadow_setMode(packet, MODE_DARKEN_MARKED), spot.alpha);
                packet = shadow_drawBox(shadow_setMode(packet, MODE_MARK), ALL_SIDES, 128);
            }
        }
        RenderContext_endPacket(render, shadow_setMode(packet, MODE_END));
    }
    shadow_spotCount = 0;
    profiler_endSection(D_006EE240);
}

/* Tests points against the view volume. toView: into its space. 0: all points are inside. */
s32 shadow_testClip(const simd::Floats *toView, const simd::Floats *points, s32 count)
{
    simd::Floats m[4];
    s32 any = 0;                /* sides that at least one point is outside of */
    s32 all = 0x3F;             /* sides that every point is outside of */

    /* matching device: volatile reads keep each row in a register, so the loop reuses the first two. */
    m[0] = ((const volatile simd::Floats *)toView)[0];
    m[1] = ((const volatile simd::Floats *)toView)[1];
    m[2] = ((const volatile simd::Floats *)toView)[2];
    m[3] = ((const volatile simd::Floats *)toView)[3];
    toView = m;

    for (s32 i = 0; i < count; i++, points++) {
        simd::Floats p = *points;
        simd::Floats t, v;
        t = __builtin_mips5900_vmulbc(15, toView[0], p, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, toView[1], p, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, toView[2], p, 4, t);
        v = __builtin_mips5900_vmaddbc(15, t, toView[3], p, 8, v);
        v = __builtin_mips5900_vaddbc(15, v, unit, 1, v);
        s32 outside = clipFlags(v);
        any |= outside;
        all &= outside;
    }
    return all ? 1 : (any & 0x3F) != 0;
}

/*
 * Sets the registers TEST_1 (0x47) and ALPHA_1 (0x42) of the GS for one step. In all steps but MODE_END nothing is written into
 * the depth buffer; what is behind other things is not drawn.
 */
u64 *shadow_setMode(u64 *packet, s32 mode)
{
    switch (mode) {
    case MODE_MARK:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x51001);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x8000000021ULL);
        break;
    case MODE_END:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x5160D);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x8000000044ULL);
        break;
    case MODE_COLOR:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x51001);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x21);
        break;
    case MODE_CLEAR:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x51001);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x5A);
        break;
    case MODE_LIGHTEN_MARKED:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x5D001);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x48);
        break;
    case MODE_DARKEN_MARKED:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x5D001);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x46);
        break;
    case MODE_DARKEN:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x51001);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x46);
        break;
    case MODE_6:
        packet = dmaPacket_addGsRegister(packet, 0x47, 0x4D001);
        packet = dmaPacket_addGsRegister(packet, 0x42, 0x46);
        break;
    }
    return packet;
}

/* out = the point on the screen, in sixteenths of a pixel as whole numbers; w = 1 / its depth. */
void shadow_projectToScreen(simd::Floats *out, const simd::Floats *toView, const simd::Floats *point)
{
    simd::Floats m[4], p = *point, t, v;
    m[0] = toView[0];
    m[1] = toView[1];
    m[2] = toView[2];
    m[3] = toView[3];
    t = __builtin_mips5900_vmulbc(15, m[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[2], p, 4, t);
    v = __builtin_mips5900_vmaddbc(15, t, m[3], p, 8, v);
    *out = v;
    /* matching device: project and convert the transformed coordinates in vf1 */
    __asm__ volatile("lqc2 $vf1,0(%0)\n\tvaddx.xyzw $vf1,$vf1,$vf0x\n\t"
                     "vdiv Q,$vf0w,$vf1w\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\t"
                     "vftoi4.xyz $vf1,$vf1\n\tvmulq.w $vf1,$vf0,Q\n\tsqc2 $vf1,0(%0)"
                     : : "r"(out) : "memory", "vf1");
}

/* out = the point on the screen. */
void shadow_project(simd::Floats *out, const simd::Floats *toView, const simd::Floats *point)
{
    simd::Floats m[4], p = *point, t, v;
    m[0] = toView[0];
    m[1] = toView[1];
    m[2] = toView[2];
    m[3] = toView[3];
    t = __builtin_mips5900_vmulbc(15, m[0], p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m[2], p, 4, t);
    v = __builtin_mips5900_vmaddbc(15, t, m[3], p, 8, v);
    *out = v;
    /* matching device: project the transformed coordinates in vf1 */
    __asm__ volatile("lqc2 $vf1,0(%0)\n\tvaddx.xyzw $vf1,$vf1,$vf0x\n\t"
                     "vdiv Q,$vf0w,$vf1w\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\t"
                     "sqc2 $vf1,0(%0)"
                     : : "r"(out) : "memory", "vf1");
}

/* A square just above the ground with the whole texture on it. */
u64 *shadow_drawSpot(u64 *packet, f32 alpha)
{
    f32 height = 0.2f;
    Quad position;
    position = Quad(Corner(-1.0f, height, -1.0f, 1.0f), Corner(1.0f, height, -1.0f, 1.0f),
                    Corner(-1.0f, height, 1.0f, 1.0f), Corner(1.0f, height, 1.0f, 1.0f));
    Quad uv;
    uv = Quad(Corner(0.0f, 0.0f, 1.0f, 0.0f), Corner(1.0f, 0.0f, 1.0f, 0.0f),
              Corner(0.0f, 1.0f, 1.0f, 0.0f), Corner(1.0f, 1.0f, 1.0f, 0.0f));
    Quad projected;
    PlainMatrix matrix;
    Corner color(1.0f, 1.0f, 1.0f, floatBits(alpha));

    Matrix_construct(&matrix);
    matrix = *(const PlainMatrix *)&shadow_toWorld;
    for (s32 i = 0; i < 4; i++)
        shadow_projectToScreen((simd::Floats *)(projected.vertices() + i), (const simd::Floats *)&matrix,
                               (const simd::Floats *)(position.vertices() + i));
    return drawQuad(packet, matrix, 4, uv, color, position);
}

/* The box around a spot: from 1.2 below the ground to 1.5 above, a little wider than the square. All its sides, or only those
 * that turn towards the camera or away from it. */
u64 *shadow_drawBox(u64 *packet, s32 sides, s32 alpha)
{
    f32 top = 1.5f, low = -1.2f, high = 1.2f;
    /* matching device: the label gives the table its address name. */
    static const Quadword corners[8] asm("shadow_boxCorners") = {
        corner(low, low, low), corner(high, low, low), corner(low, top, low), corner(high, top, low),
        corner(low, low, high), corner(high, low, high), corner(low, top, high), corner(high, top, high),
    };
    Quadword projected[8];
    Quadword face[4], screen[4];

    PlainMatrix view;
    Matrix_construct(&view);
    view = *(const PlainMatrix *)&shadow_toView;
    for (s32 i = 0; i < 8; i++)
        shadow_project((simd::Floats *)&projected[i], (const simd::Floats *)&view, (const simd::Floats *)&corners[i]);

    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < 4; j++) {
            /* matching device: read both corners before either copy, with the table offset added first. */
            s32 k = shadow_boxFaces[i][j];
            u128 local = corners[k].v;
            u128 drawn = ((Quadword *)((k << 4) + (u32)projected))->v;
            face[j].v = local;
            screen[j].v = drawn;
        }
        Vec origin = (Vec)screen[0].v;
        Vec a = sub(origin, (Vec)screen[1].v);
        Vec b = sub(origin, (Vec)screen[2].v);
        f32 facing = dot(cross(a, b), (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f));
        switch (sides) {
        case ALL_SIDES:
            break;
        case FRONT_SIDES:
            if (facing < 0.0f)
                continue;
            break;
        case BACK_SIDES:
            if (facing > 0.0f)
                continue;
            break;
        }
        Quadword color = vec4(1.0f, 1.0f, 1.0f, alpha * (1.0f / 127.0f));
        packet = dmaPacket_addPlainTriangleStrip(packet, &shadow_toWorld, 4, 0, &color, face, 0);
    }
    return packet;
}

/* The parts of the start of the program that belong to this file. */
void shadow_initializeStatics(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        Matrix_construct(&shadow_toView);
        Matrix_construct(&shadow_toTexture);
        Matrix_construct(&shadow_toWorld);
        ShadowRequest *request = shadow_requests;
        for (s32 n = 127; n != -1; n--) {
            ShadowRequest_construct(request);
            request++;
        }
    }
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        Spot *spot = shadow_spots;
        for (s32 n = 63; n != -1; n--) {
            Matrix_construct(&spot->place);
            spot++;
        }
    }
}

void shadow_initializeAtStart()
{
    shadow_initializeStatics(1, 0xFFFF);
}

/* The constructor of a request: only the one of its matrix. */
void ShadowRequest_construct(ShadowRequest *self)
{
    s32 i = 1;
    do {
        i--;
    } while (i != -1);
    Matrix_construct(&self->place);
}
}
