/*
 * The Monkey Net. The net itself, how the player swings it and how a monkey is caught: include/game/gadgets/net.h has the
 * classes and the functions that the original had inside them. docs/game/gadgets/net.md describes the course of a catch.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/net.h"
#include "m2c_ee_packed.h"

/* Names: the joints of the net, the texture of its bag, the states. They are extern so that they stand in front of the numbers of
 * the functions. */
extern const Name32 NET_BAG = {"jnt_net1"};
extern const Name32 NET_BAG_END = {"jnt_net4"};
extern const Name32 NET_HANDLE_2 = {"jnt_shaft2"};
extern const Name32 NET_HANDLE_1 = {"jnt_shaft1"};
extern const Name32 BAG_TEXTURE = {"sortOn__net1"};
extern const Name16 NET_LYING = {"NetLying"};
extern const Name16 NET_JUMPING = {"NetJumping"};
extern const Name16 NET_STANDING = {"NetStanding"};

/* Bends the handle: the net pulls at it from `point` (the monkey), the stronger the further away. */
void Net::pullTo(u128 point, f32 strength)
{
    pull = length(subtract((Vector)front, (Vector)point)) * strength;
}

/* The net is taken into the hand: nothing moves. */
void Net::onSelect()
{
    PlayerBody_setHold(player, 0);
    bagSize = 1.0f;
    for (s32 i = 0; i < 3; i++) {
        bend[i] = 0.0f;
        bendSpeed[i] = 0.0f;
    }
    pull = 0.0f;
    front = 0;
    lastFront = 0;
}

/* The bag gets its normal size back. */
void Net::onDeselect()
{
    bagSize = 1.0f;
}

/* A point is moved by b first, then by a. */
static inline void operator*=(Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    a = m;
}

/* A move by this vector, as a matrix. */
static inline Matrix translation(s128 offset)
{
    Matrix m;
    /* matching device: reserve a destination for the masked XYZ and W writes; neither instruction needs an incoming lane. */
    Vector initial;
    asm("" : "=j"(initial));
    Vector w = __builtin_mips5900_vmove(7, (Vector)offset, initial);
    w = __builtin_mips5900_vmove(8, vf0, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vf0)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (u128)w;
    m.row[1] = y;
    m.row[0] = x;
    m.row[2] = z;
    return Matrix(m);
}

/* The same size in all directions, as a matrix. */
static inline Matrix scaling(f32 size)
{
    Matrix m;
    Vector v = (Vector)simd_Vector_make(size, size, size, 0.0f);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)vf0;
    return Matrix(m);
}

/* matching device: positions are passed and returned in integer registers. */
static inline s128 pointInWorld(const Matrix &m, s128 v)
{
    Vector r = transformPoint(m, (Vector)v);
    return (s128)r;
}

static inline s128 inWorld(const Matrix &m, s128 v)
{
    Vector r = transform(m, (Vector)v);
    return (s128)r;
}

/* Puts the net into the hand, bends its handle and gives the bag its size, before it is drawn. Notes where its parts are in
 * the world: for the trail, for the hits and for a monkey in it. */
void Net::attach()
{
    Animator *animator = model->object->animator;
    PlayerBody *owner = player;
    NameCopy bagJoint = NET_BAG;
    NameCopy endJoint = NET_BAG_END;
    NameCopy handleJoints[] = {NET_HANDLE_2, NET_HANDLE_1};
    PlayerBody_putOnJoint(owner, model, JOINT_RIGHT_HAND);
    Matrix hand = *(Matrix *)&player->joints[JOINT_RIGHT_HAND];
    Matrix *local = Animator_getLocalMtxArray(animator);
    Matrix *joints = Animator_getModelMtxArray(animator);
    for (s32 i = 0; i < 2; ++i) {
        s32 index = Animator_findNode(animator, &handleJoints[i]);
        Matrix m = rotationY(bend[i]);
        if (i == 1)
            m *= scaling(bagSize);
        Matrix *joint = (Matrix *)((u32)local + ((u32)index << 6));
        m.row[3] = joint->row[3];
        *joint = m;
    }
    Animator_onLocalMtxChanged(animator);

    s32 index = Animator_findNode(animator, &bagJoint);
    Vector bag = (Vector)((Matrix *)((u32)joints + ((u32)index << 6)))->row[3];
    s128 position = pointInWorld(hand, (s128)bag);
    hold = translation(position);
    Vector toRight = (Vector)m2c_ee_vec4_bits(0, 0, 3, 0);
    Vector toLeft = (Vector)m2c_ee_vec4_bits(0, 0, -3, 0);
    Vector down = (Vector)m2c_ee_vec4_bits(0, -1, 0, 0);
    /* matching device: read the row as an integer so the first store is dropped. */
    u128 base = hold.row[3];
    Vector moved = add((Vector)base, down);
    hold.row[3] = (u128)moved;
    Vector right = add(bag, toRight);
    rimRight = (u128)pointInWorld(hand, (s128)right);
    Vector left = add(bag, toLeft);
    rimLeft = (u128)pointInWorld(hand, (s128)left);
    index = Animator_findNode(animator, &endJoint);
    HitSphere *atRim = spheres.spheres[0];
    HitSphere *atHand = spheres.spheres[1];
    atRim->radius = 4.0f;
    atHand->radius = 4.0f;
    Vector end = (Vector)((Matrix *)((u32)joints + ((u32)index << 6)))->row[3];
    s128 endPoint = inWorld(hand, (s128)end);
    bagEnd = (u128)endPoint;
    s128 ahead = m2c_ee_vec4_bits(0, 0, 10, 1);
    s128 frontPoint = inWorld(hand, ahead);
    front = (u128)frontPoint;
    u128 last = rimLeft;
    atRim->center = last;
    atHand->center = hand.row[3];
    rim[0].position = rimLeft;
    rim[1].position = rimRight;
}

static inline s32 isZero(u128 v)
{
    VectorWords equal = __builtin_mips5900_pceqw((VectorWords)v, (VectorWords)(u128)0);
    s32 mask;
    /* matching device: pack the word mask, then test it for all ones in the same register. */
    asm("ppach %0,$0,%1" : "=r"(mask) : "r"(equal));
    asm("nor %0,$0,%0\n\tsltiu %0,%0,1" : "+r"(mask));
    return mask;
}

/* Lets the handle swing like a spring: moving the net and pulling at it bend it, and it swings back. */
void Net::onUpdate()
{
    TextureScroll_update(&shine);
    Net *net = theNet;
    net->bagSize += (1.0f - net->bagSize) * 0.08f;
    if (isZero(lastFront))
        lastFront = front = 0;
    u128 now = front;
    Vector way = subtract((Vector)now, (Vector)lastFront);
    Vector toBag = subtract((Vector)bagEnd, (Vector)now);
    f32 push = (length(way) + pull * 2.2f) * 0.01f;
    if (xOf(dotVec(normalize(toBag), normalize(way))) > 0.0f)
        push = -push;
    f32 seconds = game_pictureTime;
    for (s32 i = 0; i < NET_HANDLE_JOINTS; i++) {
        bend[i] += bendSpeed[i] * seconds;
        bendSpeed[i] -= bend[i] * 40.0f;
        bend[i] += push / (i + 1);
        bendSpeed[i] -= bendSpeed[i] * 0.55f;
    }
    lastFront = now;
}

/* On which side of the player's view a direction points: 1 to one side, 2 to the other. */
s32 net_getSide(const PlayerBody *player, u128 direction)
{
    return yOf(cross((Vector)direction, (Vector)player->mover.facing)) < 0.0f ? 1 : 2;
}

/* Ends a swing when the player has no net in the hand any more: returns the state of standing, lying or falling. */
PlayerState *net_standIfPutAway(PlayerBody *player)
{
    if (player->costume->gadget != GADGET_NET)
        return playerState_createResting(player, 6, 1);
    return 0;
}

/* Makes the state; the parameters are those of the constructor in net.h. */
NetStanding *NetStanding_create(PlayerBody *player, s32 blend, u8 held, s32 stepsBefore)
{
    return new NetStanding(player, blend, held, stepsBefore);
}

/* Makes the state; the parameters are those of the constructor in net.h. */
NetLying *NetLying_create(PlayerBody *player)
{
    return new NetLying(player);
}

/* matching device: what new NetJumping(player) does, written out. The table of virtual functions is stored as a number between
 * the other stores, where a constructor would store it first. Its first two words are not functions. */
extern const s32 NetJumping_table[] asm("_ZTV10NetJumping");
extern "C" void SwingAction_construct_base(SwingAction *self, u128 name, PlayerBody *player); /* SwingAction::SwingAction */

NetJumping *NetJumping_create(PlayerBody *player)
{
    NetJumping *jumping = (NetJumping *)operator new(sizeof(NetJumping));
    SwingAction_construct_base(jumping, NET_JUMPING.name, player);
    f32 none = 0.0f;
    Swing &swing = jumping->swing;
    jumping->swing.trail.started = false;
    jumping->swing.power = none;
    jumping->swing.hitPoints = theNet->spheres.spheres;
    jumping->swing.trailLine = &theNet->rim[0].position;
    jumping->swing.trail.startFrame = 4.0f;
    jumping->swing.trail.duration = 15.0f;
    jumping->swing.trail.width = 1.0f;
    *(s32 *)jumping = (s32)(NetJumping_table + 2);
    jumping->swing.hitFrom = 10.0f;
    jumping->swing.hitTo = 12.0f;
    jumping->swing.trail.effect = "fx_pl_com_whiteblur";
    setHold(jumping->swing.holdFrame, jumping->swing.holdFromFrame, 33.0f, -1.0f);
    swing.holdUpdates = 2;
    return jumping;
}

/* Makes the state; the parameters are those of the constructor in net.h. */
NetCatch *NetCatch_create(PlayerBody *player, const SearchCone &cone, s32 wanted, s32 kind, s32 updates, s32 step, s32 blend)
{
    return new NetCatch(player, cone, wanted, kind, updates, step, blend);
}

/* The player's clothes make their net. */
Net *Net_create(PlayerBody *player)
{
    return new Net(player);
}

/* What the player does when the net is in the hand: a swing if the right stick was flicked, else nothing (0). */
PlayerState *net_createSwing(const PlayerState *state)
{
    PlayerBody *player = state->body;
    PlayerState *swing = 0;
    if (PlayerBody_wantsLieSwing(player))
        swing = NetLying_create(player);
    else if (PlayerBody_wantsJumpSwing(player))
        swing = NetJumping_create(player);
    else if (PlayerBody_wantsStandSwing(player))
        swing = NetStanding_create(player, 4, 0, 0);
    return swing;
}

/* The same angle between -180 and 180 degrees. */
f32 net_wrapAngle(f32 angle)
{
    return wrapAngle(angle);
}

/* The angle of a point, counted from the first axis (atan2 with the arguments the other way round). */
f32 net_getAngle(f32 x, f32 y)
{
    f32 angle;
    if (x == 0.0f) {
        angle = -PI / 2.0f;
        if (!(y < 0.0f))
            angle = PI / 2.0f;
    } else {
        angle = fastAtan(y / x);
        if (x < 0.0f)
            angle += y < 0.0f ? -PI : PI;
    }
    return angle;
}
