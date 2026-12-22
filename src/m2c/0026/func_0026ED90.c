/* Stops the vibration of both pads: clears each pad's vibration state and sends the resulting motor bytes.
   The state layout and the byte packing are the same as in func_0051785C. */
#include "common.h"

typedef struct PadData {
    u16 buttons;
    u8 analog[4];
} PadData;

typedef struct VibState {
    _Bool mode;
    f32 level;
} VibState;

typedef struct Pad {
    u8 pad0[4];
    s32 port;
    u32 trig;
    PadData data;
    u8 pad12[2];
    VibState vib;
} Pad;

/* matching device: a one-byte enum has its own alias set. With u8 the two motor byte stores count as dependents of
   the level load, and the scheduler then issues that load before the 255.0f constant. */
typedef enum MotorByte {
    MOTOR_OFF = 0,
    MOTOR_MAX = 255
} __attribute__((packed)) MotorByte;

extern Pad *D_00649728;
void func_0028FC90(void);
/* matching device: the actuator bytes are passed as MotorByte, where the definition takes a byte pointer. */
s32 sceVibSetActParam(s32, s32, u8 *, s32, MotorByte *);

void func_0026ED90(void)
{
    MotorByte data[2];
    u8 prof0;
    u8 prof1;
    s32 i;
    s32 m;
    s32 port;

    func_0028FC90();
    D_00649728[0].vib.mode = 0;
    D_00649728[0].vib.level = 0.0f;
    D_00649728[1].vib.mode = 0;
    D_00649728[1].vib.level = 0.0f;

    port = D_00649728[0].port;
    prof0 = 3;
    i = (s32)(D_00649728[0].vib.level * 255.0f);
    m = (i << 1) & 0xFF;
    if (D_00649728[0].vib.mode) {
        m |= 1;
    }
    data[0] = m;
    data[1] = i >> 7;
    sceVibSetActParam(port, 1, &prof0, 2, data);

    port = D_00649728[1].port;
    prof1 = 3;
    i = (s32)(D_00649728[1].vib.level * 255.0f);
    m = (i << 1) & 0xFF;
    if (D_00649728[1].vib.mode) {
        m |= 1;
    }
    data[0] = m;
    data[1] = i >> 7;
    sceVibSetActParam(port, 1, &prof1, 2, data);
}
