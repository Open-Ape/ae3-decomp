/*
 * The constructor of PlayerEntity, with those of its parts. It belongs to player.cpp and stands alone because it needs an
 * option of its own.
 *
 * matching device: -fforce-addr (build.flags) addresses the members of the parts from the start of the player.
 */
#include "game/player/player.h"

/* What a test of the ground or a wall found. */
struct WallHit {
    u128 point;
    u8 pad10[0x1C];
    bool found;                 /* 0x2C */
};

extern "C" {
extern void *const PlayerForce_vtable[], *const PlayerItemCatcher_vtable[], *const PlayerHanger_vtable[];
void setPlayer(PlayerEntity *player);       /* tells the scripts about the player */
void playerSettings_create();                           /* makes the settings and the debug object */
s32 gameMode_isTimeAttack();                            /* the kind of the stage that puts him onto the ground */
void LineHit_construct(WallHit *out, Vec from, Vec to, s32, s32, s32);  /* the first wall or ground on a line */
void *PlayerCamera_create(Player *player);            /* makes the camera that follows the player */
void *playerCamera_find();                          /* the same camera */
void cameras_add(void *camera);               /* takes it as the camera of the stage */
void cameras_change(void *camera, s32, f32);
void AreaCameraEntity_create();
void PlayerGrip_construct_base(PlayerHanger *self);         /* the constructors of what he hangs on */
void PlayerRope_construct(void *rope);
}

inline PlayerMatrix::PlayerMatrix()
{
    Matrix_construct(this);
}

/* matching device: always_inline keeps the three resets in line, past the default inlining limit. */
__attribute__((always_inline)) static inline PlayerMatrix identity()
{
    typedef long long Halves __attribute__((vector_size(16)));
    PlayerMatrix m;
    Halves zero = (Halves)(__int128_t)0;
    Halves w = __builtin_mips5900_pcpyud(zero, (Halves)__builtin_mips5900_prot3w((VecWords)vecUnit));
    u128 y = (u128)__builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VecWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VecWords)x);
    m.w = (u128)w;
    m.y = y;
    m.x = x;
    m.z = z;
    return PlayerMatrix(m);
}

inline void PlayerTrack::clear()
{
    time = 0.0f;
    curve = 0;
    f32 zero = time;
    u128 origin = simd_Vector_make(zero, zero, zero, 1.0f);
    end = origin;
    start = origin;
    value = origin;
    matrix = identity();
}

inline PlayerTrack::PlayerTrack()
{
    clear();
}

inline PlayerBar::PlayerBar()
{
    track.clear();
    pending = false;
    active = false;
    delay = 0.0f;
    speed = 0.0f;
}

inline PlayerZone::PlayerZone() : matrix(identity())
{
    u128 origin = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    to = origin;
    from = origin;
    active = false;
}

inline PlayerItemCatcher::PlayerItemCatcher(PlayerEntity *player)
{
    owner = player;
    methods = PlayerItemCatcher_vtable;
}

inline PlayerForce::PlayerForce(PlayerEntity *player)
{
    methods = PlayerForce_vtable;
    owner = player;
}

inline PlayerHanger::PlayerHanger()
{
    PlayerGrip_construct_base(this);
    methods = PlayerHanger_vtable;
    PlayerRope_construct(rope);
}

inline void PlayerDashBall::clear()
{
    first = 0;
    count = 0;
    for (u32 i = 0; i < 32; i++)
        entries[i] = 0;
}

/*
 * Makes the player at a place: his parts, the settings, his own code and body (Player_create), the camera, and starts the first
 * state. In some stages the place is only near the ground, and he is put onto it.
 */
PlayerEntity::PlayerEntity(const simd::Octaword &name, s32 character, s32 costume, u128 position, u128 facing)
    : Entity("Player", sizeof(PlayerEntity), name, ENTITY_PLAYER), itemCatcher(this), force(this)
{
    dashBall.clear();
    heroSwitch = 0;
    setPlayer(this);
    playerSettings_create();
    if (gameMode_isTimeAttack()) {
        Vec rise = __builtin_mips5900_vmulf(15, upAxis(), 15.0f, rise);
        WallHit ground;
        Vec from, to;
        Vec start = (Vec)position;
        to = __builtin_mips5900_vsub(15, start, rise, to);
        from = __builtin_mips5900_vadd(15, start, rise, from);
        LineHit_construct(&ground, from, to, 0, 0, 0);
        if (ground.found)
            position = ground.point;
    }

    player = Player_create(this, character, costume, position, facing);
    part = &player->part;
    mainPart = &player->mainPart;
    *(u128 *)&this->position = player->body->position();
    cameras_add(PlayerCamera_create(player));
    cameras_change(playerCamera_find(), 0, 0.0f);
    AreaCameraEntity_create();
    Player_start(player, player->body);
}
