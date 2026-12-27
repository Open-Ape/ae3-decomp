/*
 * The player and what is under and around him: moving along with the ground (platforms), touching objects, water and other liquids,
 * and what the ground is made of. At the end the objects that exist once for the player are made and deleted.
 */
#include "game/player/player.h"

struct TouchedList;

/* An object that a ball touches. */
struct TouchedObject {
    struct Touchable {
        virtual void virtual_00();
        virtual void virtual_04();
        virtual void virtual_08();
        virtual void virtual_0C();
        virtual void virtual_10();
        virtual void touch(void *who, s32, s32 part, u128 where) throw();       /* 0x14 */
    } *object;
    s32 part;
};

extern "C" {
void *_Znwj(u32 size);
void _ZdlPv(void *);

void Mover_moveWith(Mover *mover, const void *matrix);               /* moves and turns it along with a matrix */
void EntityHitList_destruct(TouchedList *list) throw();                      /* the destructor */
void playerDebug_addSphere(s32 color, u128 center, f32 radius, u8) throw();
s32 PlayerBody_isInAir(PlayerBody *self) throw();
s32 player_getCostume() throw();
void *attrVolumes_find(u128 point);                                    /* the liquid at a point, 0: there is none */
s32 GroundContact_isInWater(GroundContact *self);
void GroundContact_findLiquidAt(GroundContact *self, u128 point);
void *ExdbWallAttr_getTypeName();                                              /* the table of materials */
void *configPool_findTable(const char *file, void *table);                 /* reads a file into it */
const simd::Octaword *ExdbWallAttr_getRow(void *table, s32 row);

void PlayerSettings_construct(PlayerSettings *settings);                       /* the constructor */
void HitList_construct(void *attacks);                                  /* the constructor of the list of all attacks */
void HitList_destruct(void *attacks);                                  /* its destructor */
void playerDebug_create();
void playerDebug_delete();
extern void *D_00697CF8;                                            /* the list of all attacks */
extern PlayerSettings *playerSettings;
}

struct TouchedList {
    TouchedObject *items;
    s32 count;
    bool active;

    ~TouchedList() { EntityHitList_destruct(this); }
};

extern "C" TouchedList FoundObjects_constructInSphere(u128 center, f32 radius, void *, s32) throw();   /* everything that a ball touches */

/* The first thing that a line through the stage hits. */
struct GroundHit {
    struct Mover {
        void *unknown_00[3];
        s32 (*getMatrix)(Mover **, u128 joint, AxisMatrix *matrix);
    };

    u128 point;
    u8 pad10[0x10];
    Mover **object;             /* 0x20: the object that has this ground, 0: the stage */
    u8 pad24[4];
    s32 part;
    u8 found;                   /* 0x2C */
};

extern "C" {
void LineHit_construct(GroundHit *hit, u128 from, u128 to, s32, s32, s32);
extern const u128 D_00713110;                                       /* the name of the matrix of an object */

/* Moves and turns him along with a matrix, for example that of a platform. mode 3: only while he does not go up or down. How far
 * he was moved in this frame is counted in carriedBy. */
void PlayerBody_carry(PlayerBody *self, const void *matrix, s32 mode)
{
    if (mode < 0)
        mode = 0;
    if (mode != 3 || self->mover.velocity.height.value == 0.0f) {
        u128 before = self->position();
        Mover_moveWith(&self->mover, matrix);
        u128 after = self->position();
        Vec so = *(Vec *)&self->carriedBy;
        Vec way = __builtin_mips5900_vsub(15, (Vec)after, (Vec)before, (Vec)after);
        self->carried = true;
        *(Vec *)&self->carriedBy = __builtin_mips5900_vadd(15, so, way, so);
    }
}

/* Looks for ground from 5 units above his feet (or the ledge he holds on to) to 5 below. If an object has it, he moves with it. */
void PlayerBody_followGround(PlayerBody *self)
{
    GroundHit hit;
    AxisMatrix matrix;
    self->carried = false;
    Vec position = (Vec)self->position();
    Vec from = add(add(position, *(Vec *)&self->hangOffset), scale(upAxis(), 5.0f));
    Vec to = subtract(from, scale(upAxis(), 10.0f));
    self->carriedBy = makeVecHighFirst(0, 0, 0, 0);
    LineHit_construct(&hit, (u128)from, (u128)to, 0, 0, 0);
    if (hit.found && hit.object) {
        Matrix_construct(&matrix);
        if ((*hit.object)->getMatrix(hit.object, D_00713110, &matrix) & 0xFF)
            PlayerBody_carry(self, &matrix, -1);
    }
}

/* A ball with which he touches objects. */
struct TouchBall {
    u128 center;
    f32 radius;

    TouchBall() {}
};

/* matching device: a function of its own, which also settles the registers of the loop. */
static inline void touch(TouchedObject::Touchable *object, void *who, s32 part, u128 where)
{
    object->touch(who, 0, part, where);
}

/* He touches what is around his chest (a ball of 5.5 units) and, on the ground, what is at his feet (1.5). As a monkey at a bar the
 * first ball is 3 units higher. */
void PlayerBody_touchObjects(PlayerBody *self)
{
    if ((self->stateFlags & STATE_NO_TOUCH) == 0) {
        TouchBall balls[2];
        balls[0].center = self->joints[JOINT_CHEST].position;
        balls[0].radius = 5.5f;
        if (self->action == ACTION_CLIMB && player_getCostume() == COSTUME_MONKEY)
            *(Vec *)&balls[0].center = add(*(Vec *)&balls[0].center, (Vec)makeVec(0.0f, 3.0f, 0.0f, 0.0f));
        s32 inAir = PlayerBody_isInAir(self);
        s32 count = 1;
        if (!inAir) {
            balls[1].center = self->position();
            balls[1].radius = 1.5f;
            count = 2;
        }
        if (count != 0) {
            s32 left = count;
            TouchBall *ball = balls;
            do {
                u128 center = ball->center;
                f32 radius = ball->radius;
                TouchedList touched = FoundObjects_constructInSphere(center, radius, 0, 1);
                for (s32 i = 0; i < touched.count; ++i)
                    touch(touched.items[i].object, currentPlayer, touched.items[i].part, ball->center);
                ++ball;
                playerDebug_addSphere(2, center, radius, 0);
            } while (--left != 0);
        }
    }
}

/*
 * GroundContact
 */

void GroundContact_findLiquid(GroundContact *self, u128 point)
{
    GroundContact_findLiquidAt(self, point);
}

/* The liquid at a point, and the height of its surface if he can swim in it. */
void GroundContact_findLiquidAt(GroundContact *self, u128 point)
{
    self->liquid = (LiquidArea *)attrVolumes_find(point);
    if (GroundContact_isInWater(self))
        self->liquidHeight = self->liquid->height;
}

/* Whether he can swim here. */
s32 GroundContact_isInWater(GroundContact *self)
{
    LiquidArea *liquid = self->liquid;
    s32 swims = false;
    if (liquid) {
        s32 kind = liquid->kind;
        if (kind == LIQUID_WATER || kind == LIQUID_ICE_WATER)
            swims = true;
    }
    return swims;
}

/* How the liquid here hurts him (LiquidHarm). */
s32 GroundContact_getHarm(GroundContact *self)
{
    LiquidArea *liquid = self->liquid;
    if (liquid) {
        if (liquid->kind == LIQUID_LAVA)
            return HARM_LAVA;
        if (liquid->kind == LIQUID_HOT_WATER)
            return HARM_HOT_WATER;
        if (liquid->kind == LIQUID_ICE_WATER)
            return HARM_ICE_WATER;
        if (liquid->kind == LIQUID_5)
            return HARM_PLAIN;
    }
    return HARM_NONE;
}

/* The line of the table wallattr.exdb for the ground under him: the sounds and the dust of his steps. In water it is line 9. */
const simd::Octaword *GroundContact_getMaterial(GroundContact *self)
{
    const simd::Octaword *material;
    if (GroundContact_isInWater(self))
        material = ExdbWallAttr_getRow(configPool_findTable("wallattr.exdb", ExdbWallAttr_getTypeName()), 9);
    else
        material = self->material;
    return material;
}

/*
 * What exists once for the player: his settings, the list of his attacks, the lines for testing
 */

void playerSettings_create()
{
    PlayerSettings *settings = (PlayerSettings *)_Znwj(sizeof(PlayerSettings));
    PlayerSettings_construct(settings);
    playerSettings = settings;
    void *attacks = _Znwj(4);
    HitList_construct(attacks);
    D_00697CF8 = attacks;
    playerDebug_create();
}

void playerSettings_delete()
{
    playerDebug_delete();
    void *attacks = D_00697CF8;
    if (attacks) {
        HitList_destruct(attacks);
        _ZdlPv(attacks);
        D_00697CF8 = 0;
    }
    if (playerSettings) {
        _ZdlPv(playerSettings);
        playerSettings = 0;
    }
}

}
