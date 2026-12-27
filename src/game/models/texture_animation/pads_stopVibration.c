/*
 * Stops the motors of both controllers at once. A part of texture_animation.cpp, which describes the structs; it stands here
 * because only C has enums of one byte.
 */
#include "common.h"

typedef struct {
    _Bool small;
    f32 big;
} Vibration;

typedef struct {
    u8 *buffer;
    s32 socket;
    s32 pressed;
    u16 buttons;
    u8 sticks[4];
    Vibration vibration;        /* 0x14 */
} Pad;

/* matching device: a type of its own; with u8 the compiler orders the loads after the stores of the motor bytes. */
typedef enum { MOTOR_OFF = 0, MOTOR_MAX = 255 } __attribute__((packed)) MotorByte;

extern Pad *padManager;                 /* begins with both controllers */
void vibration_stopAll(void);               /* stops the vibrations that run by themselves */
s32 sceVibSetActParam(s32 socket, s32, u8 *profile, s32 size, MotorByte *motors);

void pads_stopVibration(void)
{
    MotorByte motors[2];
    u8 profile0;
    u8 profile1;
    s32 strength;
    s32 first;
    s32 socket;

    vibration_stopAll();
    padManager[0].vibration.small = 0;
    padManager[0].vibration.big = 0.0f;
    padManager[1].vibration.small = 0;
    padManager[1].vibration.big = 0.0f;

    /* The library wants 9 bits: the weak motor in bit 0, the strength of the strong one in the 8 bits above. */
    socket = padManager[0].socket;
    profile0 = 3;
    strength = (s32)(padManager[0].vibration.big * 255.0f);
    first = (strength << 1) & 0xFF;
    if (padManager[0].vibration.small)
        first |= 1;
    motors[0] = first;
    motors[1] = strength >> 7;
    sceVibSetActParam(socket, 1, &profile0, 2, motors);

    socket = padManager[1].socket;
    profile1 = 3;
    strength = (s32)(padManager[1].vibration.big * 255.0f);
    first = (strength << 1) & 0xFF;
    if (padManager[1].vibration.small)
        first |= 1;
    motors[0] = first;
    motors[1] = strength >> 7;
    sceVibSetActParam(socket, 1, &profile1, 2, motors);
}
