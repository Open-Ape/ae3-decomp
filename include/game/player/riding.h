#ifndef GAME_PLAYER_RIDING_H
#define GAME_PLAYER_RIDING_H

/*
 * Riding: the player sits in a vehicle (a tank, a car, a rowing boat or a robot).
 *
 * The vehicle moves itself; the player is put on its seat in every frame. In the tank L2 lets the player disappear inside and
 * come out again. In the boat each stick moves one oar. The jump buttons end the ride. The name Riding is the original one.
 */

#include "game/gadgets/action.h"
#include "game/gadgets/camera.h"
#include "game/gadgets/slingshot.h"
#include "game/player/matrix.h"

/* Vehicle::state: which vehicle it is. The names of the motions tell it: "vcl_w_tnk", "vcl_w_car", "boa_w_std", "vcl_w_rob". */
enum VehicleKind {
    VEHICLE_TANK = 0,
    VEHICLE_CAR = 1,
    VEHICLE_BOAT = 2,
    VEHICLE_ROBOT = 3
};

struct Boat;

/* The vehicle as the player uses it. The class belongs to the area objects. */
struct RiddenVehicle {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual Boat *query(u128 name);     /* 0x08: another face of the object ("vehicleBoatIF"), or 0 */
    virtual void virtual_0C();
    virtual void virtual_10();
    virtual void virtual_14();
    virtual void virtual_18();
    virtual void virtual_1C();
    virtual void virtual_20();
    virtual void virtual_24();
    virtual void virtual_28();
    virtual void enter();               /* 0x2C: the player sits in it now */
    virtual void leave();               /* 0x30 */

    u8 unknown_04[0x54];
    s32 kind;                           /* 0x58: VehicleKind */
    u8 inside;                          /* 0x5C: VehicleEntity_setInsideView sets it: the player is inside the tank */
    f32 life;                           /* 0x60: at 0 the player has to get out */
};

/* A part of the model that swings by itself, such as a scarf (PlayerModel::chains). */
struct SwingingPart {
    u8 unknown_00[0x4D];
    bool shown;                         /* 0x4D */
    u8 unknown_4E[6];
    f32 strength;                       /* 0x54: 1 is normal, probably how much it swings */
};

struct SwingingParts {
    u8 unknown_00[0x20];
    SwingingPart *first;                /* 0x20 */
};

/* The motions in the boat. */
enum RowingMotion {
    ROW_NOT,
    ROW_BOTH,
    ROW_RIGHT,                          /* only the right oar moves */
    ROW_LEFT
};

struct MotionName : simd::Octaword {
    MotionName() {}
    void operator=(const simd::Octaword &name) { *(simd::Octaword *)this = name; }
};

struct Riding;

/* In the boat the camera looks from the other side. */
struct RidingCamera : CameraHook {
    Riding *state;                      /* 0x0C */

    RidingCamera(s32 place) : CameraHook(place) {}
    virtual ~RidingCamera() {}
    virtual void aim(FollowCamera *camera);
};

struct Riding : PlayerState {
    PlayerState *(Riding::*step)();     /* 0x2C: begin, sit, drive; in the tank also climbIn and hide */
    RiddenVehicle *vehicle;             /* 0x34 */
    const AxisMatrix *seat;             /* 0x38: the player is put here in every frame; 0: stays where he or she is */
    f32 time;                           /* 0x3C: seconds in this step */
    MotionName rowing[4];               /* 0x40: the motions in the boat, by RowingMotion */
    RidingCamera camera;                /* 0xC0 */

    inline Riding(PlayerBody *player, const AxisMatrix *place) NOT_INLINED;
    virtual ~Riding();
    virtual void preDraw();
    virtual void interact();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *sit();
    PlayerState *drive();
    PlayerState *climbIn();
    PlayerState *hide();

    void putOnSeat() __attribute__((always_inline));
    PlayerState *getOut() __attribute__((always_inline));
};                                      /* 0xD0 */

extern "C" PlayerState *Riding_create(PlayerBody *player, const AxisMatrix *seat);

#endif
