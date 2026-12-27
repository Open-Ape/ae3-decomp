#include "common.h"

/* Inferred from seven records spaced 0x30 bytes apart in the caller's 0x210-byte block. */
typedef struct {
    s128 lo, hi;
    s32 field20;
    f32 x, y;
} Entry;
typedef struct {
    s128 data[6];
    f32 field60, field64, field68, field6C, field70;
    u8 pad74[12];
    Entry entries[7];
    s128 tail[2];
    s32 field1F0;
    f32 field1F4;
    u8 pad1F8[8];
    f32 field200, field204;
} Settings;

/* Start values for the settings of a station camera: range 200, axis 80, blends of half a second, all eight sections
 * unused (-1000). */
void StationCameraEntitySettings_construct(Settings *self)
{
    /* matching device: reserve the unused 32-byte frame. */
    volatile s128 scratch[2];
    /* matching device: -fno-schedule-insns keeps the initializers in the required groups. */
    self->field6C = -1000.0f;
    self->data[0] = 0;
    self->data[1] = 0;
    self->data[4] = 0;
    self->data[5] = 0;
    self->entries[6].y = -1000.0f;
    self->entries[6].x = -1000.0f;
    self->entries[5].y = -1000.0f;
    self->entries[5].x = -1000.0f;
    self->field60 = 200.0f;
    self->data[2] = 0;
    self->entries[4].y = -1000.0f;
    self->entries[4].x = -1000.0f;
    self->entries[3].y = -1000.0f;
    self->entries[3].x = -1000.0f;
    self->field64 = 80.0f;
    self->data[3] = 0;
    self->entries[2].y = -1000.0f;
    self->entries[2].x = -1000.0f;
    self->field68 = 0.07f;
    self->tail[0] = 0;
    self->field1F4 = 132.0f;
    self->tail[1] = 0;
    self->entries[6].lo = 0;
    self->entries[6].hi = 0;
    self->entries[5].lo = 0;
    self->entries[5].hi = 0;
    self->entries[4].lo = 0;
    self->entries[1].y = -1000.0f;

    f32 half = 0.5f;
    self->entries[1].x = -1000.0f;
    self->entries[0].y = -1000.0f;
    self->entries[0].x = -1000.0f;
    self->field70 = -1000.0f;
    self->entries[4].hi = 0;
    self->field200 = half;
    self->entries[3].lo = 0;
    self->field204 = half;
    self->entries[3].hi = 0;
    self->entries[2].lo = 0;
    self->entries[2].hi = 0;
    self->entries[1].lo = 0;
    self->entries[1].hi = 0;
    self->entries[0].lo = 0;
    self->entries[0].hi = 0;
}
