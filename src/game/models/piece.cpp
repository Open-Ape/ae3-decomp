/*
 * Pieces of things that break, the way of a monkey through the areas of the stage, and the player's object (piece.h).
 */
#include "game/models/piece.h"
#include "game/models/area_path.h"
#include "game/models/scene.h"
#include "m2c_ee_packed.h"

#define PI 3.1415927f

struct Random;

extern "C" {
extern f32 game_pictureRate;          /* frames per second */
extern f32 game_pictureTime;          /* seconds per frame */
extern Random gameRandom;       /* the random numbers of the game */
extern Entity *model_currentPlayer;

f32 Random_float(Random *, f32 min, f32 max);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
Matrix *Matrix_fromQuaternion(Matrix *out, u128 quaternion);
void Model_setMatrix(Model *, const Matrix *);            /* puts a model there */

}

/* The low word of a vector as a number. */
static inline f32 getX(u128 v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 length(simd::Floats d)
{
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX((u128)d));
}

static inline f32 distance(u128 a, simd::Floats b)
{
    return length(__builtin_mips5900_vsub(15, (simd::Floats)a, b, b));
}

static inline f32 distance(simd::Floats a, simd::Floats b)
{
    simd::Floats d;
    d = __builtin_mips5900_vsub(15, a, b, d);
    return length(d);
}

extern "C" {
/* The constructor of AreaPath stands here: piece/AreaPath_construct.cpp */

/* Writes the way from the first entry to this one into areas. -1: the way is empty. */
void AreaPath_keep(AreaPath *self, s32 entry)
{
    s32 i = entry;
    self->length = 0;
    while (i != -1) {
        self->length++;
        if (i == 0)
            break;
        i = self->entries[i].parent;
    }
    self->areas = new Area *[self->length];
    i = entry;
    for (s32 k = self->length - 1; k >= 0; k--) {
        self->areas[k] = self->entries[i].area;
        i = self->entries[i].parent;
    }
}

void AreaPath_destruct_base(AreaPath *self)
{
    delete[] self->areas;
}

void AreaPath_destruct(AreaPath *self)
{
    delete[] self->areas;
}

/* Makes an entry of the area and of all areas that hang together with it and lie within radius of the centre. */
void AreaPath_collect(AreaPath *self, Area *area, u128 centre, bool insideGroup, bool isNeighbour, f32 radius)
{
    if (!isNeighbour)
        NavMark_clearAll((AreaMarks *)area->stage->marks);
    AreaMark *mark = (AreaMark *)area->mark;
    if (NavMark_get(mark))
        return;
    if (self->group && insideGroup && !NavRange_contains(self->group, area))
        return;
    if (distance(centre, NavTriangle_getCentre(area)) < radius) {
        s32 n = self->count;
        self->count = n + 1;
        self->entries[n].area = area;
        NavMark_set(mark, 1);
        for (s32 i = 0; i < NavTriangle_getLinkCount(area); i++)
            AreaPath_collect(self, NavTriangle_getNeighbour(area, i), centre, insideGroup, true, radius);
    }
}

/* AreaPath_link stands here: piece/AreaPath_link.cpp */

/* The entry of an area, or -1. */
s32 AreaPath_indexOf(AreaPath *self, Area *area)
{
    s32 index = -1;
    for (s32 i = 0; i < self->count; i++) {
        if (self->entries[i].area == area) {
            index = i;
            break;
        }
    }
    return index;
}

/* Finds the shortest way from entry 0 to every other one (Dijkstra). */
void AreaPath_search(AreaPath *self)
{
    self->entries[0].parent = -1;
    self->entries[0].cost = 0.0f;
    for (;;) {
        f32 cost = FLT_MAX;
        s32 nearest = -1;
        s32 i;
        for (i = 0; i < self->count; i++) {
            if (!self->entries[i].visited && self->entries[i].cost < cost) {
                cost = self->entries[i].cost;
                nearest = i;
            }
        }
        if (cost == FLT_MAX || nearest == -1)
            break;

        AreaPathEntry *from = &self->entries[nearest];
        from->visited = true;
        u128 centre = (u128)NavTriangle_getCentre(from->area);
        for (i = 0; i < from->links.count; i++) {
            AreaPathEntry *to = &self->entries[from->links.entry[i]];
            if (to->visited)
                continue;
            switch (from->links.kind[i]) {
            case AREA_LINK_WALK:
            case AREA_LINK_2: {
                u128 other = (u128)NavTriangle_getCentre(to->area);
                cost = distance((simd::Floats)centre, (simd::Floats)other);
                break;
            }
            case AREA_LINK_TRACK:
                cost = NavRoute_getLength(NavTriangle_getRoute(from->area, from->links.exit[i]));
                break;
            }
            cost += from->cost;
            if (cost < to->cost) {
                to->parent = nearest;
                to->cost = cost;
            }
        }
    }
}

/* The entry whose area has its centre nearest to the point; -1 if there are no entries. */
s32 AreaPath_findNearest(AreaPath *self, u128 point)
{
    s32 index = -1;
    f32 best = FLT_MAX;
    for (s32 i = 0; i < self->count; i++) {
        f32 value = distance(point, NavTriangle_getCentre(self->entries[i].area));
        if (value < best) {
            best = value;
            index = i;
        }
    }
    return index;
}

static inline f32 negate(f32 value) { return -value; }

/* The same for the farthest. */
s32 AreaPath_findFarthest(AreaPath *self, u128 point)
{
    s32 index = -1;
    f32 best = negate(FLT_MAX);
    for (s32 i = 0; i < self->count; i++) {
        f32 value = distance(point, NavTriangle_getCentre(self->entries[i].area));
        if (value > best) {
            best = value;
            index = i;
        }
    }
    return index;
}

static inline Area *getArea(AreaPath *self, s32 i) { return self->areas[i]; }

s32 AreaPath_getExit(AreaPath *self, s32 i)
{
    Area *area = getArea(self, i);
    Area *next = getArea(self, i + 1);
    for (s32 exit = 0; exit < 3; exit++) {
        if (NavTriangle_getNeighbour(area, exit) == next)
            return exit;
    }
    return 0;
}

/* The piece is gone. */
void Piece_removeModel(Piece *self, Scene *scene)
{
    if (self->model) {
        Scene_deleteModel(scene, self->model);
        self->model = 0;
    }
}
}

/* The part of a model that this file writes. */
struct PieceModel {
    u8 unknown_00[0x30];
    u8 isVisible;
};

static inline simd::Floats scale(simd::Floats v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline simd::Floats add(simd::Floats a, simd::Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline u128 withW(u128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

/* The quaternion of a turn around an axis. */
static inline u128 axisTurn(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    simd::Floats v = __builtin_mips5900_vmulf(15, (simd::Floats)axis, s, (simd::Floats)axis);
    return withW((u128)v, fastCos(half));
}

static inline Matrix turnMatrix(u128 quaternion)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, quaternion));
}

static inline Matrix turn(u128 axis, f32 angle)
{
    Matrix m;
    m = turnMatrix(axisTurn(axis, angle * 0.5f));
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline f32 truncate(f32 x)
{
    f32 r;
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 remainder(f32 x, f32 y) { return x - truncate(x / y) * y; }

/* The same angle between -PI and PI. */
static inline f32 wrapAngle(f32 a)
{
    if (a < 0.0f)
        return remainder(a - PI, 2 * PI) + PI;
    return remainder(a + PI, 2 * PI) - PI;
}

static inline void turnBy(f32 &angle, f32 by) { angle = wrapAngle(angle + by); }

static inline f32 getY(s128 v)
{
    f32 y;
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}

static inline s128 withY(s128 v, f32 y)
{
    s128 low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

extern "C" {
/* Puts the model where the piece is. In its last twelve frames the piece blinks: every third frame it is hidden. */
void Piece_preDraw(Piece *self)
{
    if (self->model) {
        s32 framesLeft = (s32)(self->lifeTime * game_pictureRate);
        bool isVisible = true;
        if (framesLeft < 12)
            isVisible = framesLeft % 3 != 0;
        ((PieceModel *)self->model)->isVisible = isVisible;
        Matrix matrix = self->matrix * turn(self->axis, self->angle);
        Model_setMatrix(self->model, &matrix);
    }
}

/* Moves the piece on by one frame. False: its time is over. origin is not used. */
bool Piece_update(Piece *self, u128 origin, f32 floor)
{
    f32 seconds = game_pictureTime;
    self->delay -= seconds;
    if (self->delay > 0.0f) {
        /* It only trembles. */
        f32 by = self->spin * Random_float(&gameRandom, -1.2f, 1.5f) * seconds;
        turnBy(self->angle, by);
        return true;
    }
    self->lifeTime -= seconds;
    if (self->lifeTime < 0.0f)
        return false;

    s128 velocity = (s128)self->velocity.quad;
    simd::Floats moved = add(self->matrix.row[3], scale((simd::Floats)velocity, seconds));
    s128 position = (s128)moved;
    f32 rate = 60.0f / game_pictureRate;
    f32 drag = 1.0f - rate * 0.03f;
    f32 spinDrag = 1.0f - rate * 0.01f;
    f32 y = getY(position);
    if (y < floor) {
        /* It lies on the floor and slides. */
        y = floor;
        self->velocity = (u128)withY(velocity, 0.0f);
        drag = spinDrag = 0.8f;
    }
    self->velocity = scale(self->velocity, drag);
    self->velocity = add(self->velocity, (simd::Floats)m2c_ee_vec4_bits(0.0f, -5.4f, 0.0f, 0.0f));
    position = withY(position, y);
    f32 spin = self->spin;
    turnBy(self->angle, spin * seconds);
    self->matrix.row[3] = (u128)position;
    self->spin = spin * spinDrag;
    return true;
}

void PieceEntity_construct(PieceEntity *self, const Breakage *breakage, u128 from, u128 blow);

PieceEntity *PieceEntity_create(const Breakage *breakage, u128 from, u128 blow)
{
    PieceEntity *self = (PieceEntity *)operator new(sizeof(PieceEntity));
    PieceEntity_construct(self, breakage, from, blow);
    return self;
}

Entity *getPlayer()
{
    return model_currentPlayer;
}

void setPlayer(Entity *player)
{
    if (player) {
        model_currentPlayer = player;
        return;
    }
    model_currentPlayer = 0;
}

bool isPlayer(const Entity *entity)
{
    return entity == model_currentPlayer;
}
}

extern "C" {
extern const void *PieceEntity_vtable[], *Entity_vtable[];
extern const char D_006E4850[], D_006E4858[];           /* "piece" and "Piece" */
extern const simd::Octaword D_006E4830;                 /* "default" */
simd::Octaword Octaword_fromText(const char *);
void Entity_construct_base(PieceEntity *, const char *className, s32 size, const simd::Octaword &name, s32 kind);
void Entity_kill(Entity *);
void PieceEntity_placePieces(PieceEntity *self, const Breakage *breakage, u128 from, u128 blow);

void PieceEntity_construct(PieceEntity *self, const Breakage *breakage, u128 from, u128 blow)
{
    Entity_construct_base(self, D_006E4858, sizeof(PieceEntity), Octaword_fromText(D_006E4850), ENTITY_SYSTEM);
    Piece **pieces = &self->pieces;
    u32 count = breakage->count;
    *(const void ***)self = PieceEntity_vtable;
    self->count = count;
    *pieces = new Piece[count];
    simd::Octaword name = D_006E4830;
    self->scene = SceneManager_find(getSceneManager(), name);
    self->origin = breakage->matrix.row[3];
    self->floor = getY((s128)self->origin.quad) + getY((s128)breakage->matrix.row[1].quad) * breakage->size * 0.3f;
    PieceEntity_placePieces(self, breakage, from, blow);
}

/* PieceEntity_placePieces stands here: piece/PieceEntity_placePieces.cpp */

static inline void destroy(PieceEntity *self)
{
    *(const void ***)self = PieceEntity_vtable;
    for (s32 i = 0; i < self->count; i++) {
        Piece *piece = &self->pieces[i];
        if (piece->model)
            Piece_removeModel(piece, self->scene);
    }
    delete[] self->pieces;
    *(const void ***)self = Entity_vtable;
}

void PieceEntity_destruct(PieceEntity *self)
{
    destroy(self);
}

void PieceEntity_delete(PieceEntity *self)
{
    destroy(self);
    operator delete(self);
}

void PieceEntity_preDraw(PieceEntity *self)
{
    self->position = self->origin;
    for (s32 i = 0; i < self->count; i++) {
        Piece *piece = &self->pieces[i];
        if (piece->model)
            Piece_preDraw(piece);
    }
}

void PieceEntity_update(PieceEntity *self)
{
    s32 left = 0;
    for (s32 i = 0; i < self->count; i++) {
        Piece *piece = &self->pieces[i];
        if (piece->model) {
            bool isOver = !Piece_update(piece, self->origin, self->floor);
            if (isOver)
                Piece_removeModel(&self->pieces[i], self->scene);
            else
                left++;
        }
    }
    if (left == 0)
        Entity_kill(self);
}
}
