#include "common.h"
#include "game/vehicles/VehicleEntity_robot.h"

/* Layouts inferred from the matrix rows, the hit list and the virtual call. */
struct Target;
struct Entry { Target *target; s32 flags; };
struct Hits { Entry *entries; s32 count; u8 pad[8]; };
struct Matrix { s128 row[4]; };
struct Event { s128 axis, point; f32 value; s128 zero; s64 serial; };
struct Methods { u8 pad[0x18]; s32 (*receive)(Target *, VehicleEntity_robot *, s32, Event *); };
struct Target { Methods *vt; };
struct Name { s128 a, b; };

extern "C" {
extern Name D_0071F130;
void FoundObjects_constructInSphere(Hits *, s128, f32, VehicleEntity_robot *, u8);
void Matrix_construct(Matrix *);
void RigidBody_getMatrix(void *, Matrix *);
Target *getPlayer();
void VehicleEntity_robot_playPunchHitSmall02Sound(VehicleEntity_robot *);
void VehicleEntity_robot_playPunchHitBigSound(VehicleEntity_robot *);
void vibration_play(s32, const Name &, f32, f32);
void VehicleEntity_robot_setState(VehicleEntity_robot *, s32);
void EntityHitList_destruct(Hits *);

/* Hits everything in a sphere around a fist or in front of the robot, except the player, and makes the robot recoil;
 * true if something was there. */
s32 VehicleEntity_robot_hitInSphere(VehicleEntity_robot *a, const Matrix *pos, f32 radius, f32 strength)
{
    Hits hits;
    FoundObjects_constructInSphere(&hits, pos->row[3], radius, a, 4);
    Matrix m;
    Matrix_construct(&m);
    RigidBody_getMatrix((u8 *)&a->motion, &m);
    s128 axis = m.row[2];
    s128 point = pos->row[3];

    for (s32 i = 0; i < hits.count; ++i) {
        Target *target = hits.entries[i].target;
        if (target == getPlayer())
            continue;

        Event e;
        e.axis = axis;
        e.point = point;
        e.value = strength;
        e.zero = 0;
        e.serial = a->serial;

        s32 r = target->vt->receive(target, a, 0, &e);
        /* matching device: preserve both response tests as XORs before branching. */
        if ((r ^ 1) != 0) {
            if ((r ^ 2) != 0)
                continue;
            /* matching device: reload the receiver for the second response. */
            asm("" : "+r"(a));
            VehicleEntity_robot_playPunchHitSmall02Sound(a);
        } else {
            VehicleEntity_robot_playPunchHitBigSound(a);
        }

        Name key = D_0071F130;
        vibration_play(0, key, 1.0f, 1.0f);
        VehicleEntity_robot_setState(a, 12);
    }

    s32 count = hits.count;
    EntityHitList_destruct(&hits);
    return count > 0;
}
}
