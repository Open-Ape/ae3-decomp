#include "common.h"

typedef int Words __attribute__((mode(V4SI)));

extern Words butanko_findGround(const Words *point);
extern Words thief_findGround(const Words *point);
extern Words groundGenerator_findGround(const Words *point);
extern Words skyGenerator_findGround(const Words *point);
extern Words cameraEnemy_findGround(const Words *point);
extern Words shieldRobot_findGround(const Words *point);
extern Words srb_findGround(const Words *point);
extern Words sufo_findGround(const Words *point);
extern Words elephant_findGround(const Words *point);
extern void Puppet_setPosition(void *object, const Words *point);

typedef struct {
    u8 fields[0x40];
    Words position;
} ProbeObject;

static inline void update_position(ProbeObject *object, Words (*probe)(const Words *))
{
    Words point = object->position;
    Words result = probe(&point);
    Puppet_setPosition(object, &result);
}

/* Applies the ground probe to the puppet's current position during navigation updates. */
void butanko_putOnGround(void *object)
{
    update_position(object, butanko_findGround);
}

/* Applies the ground probe to the puppet's current position during navigation updates. */
void thief_putOnGround(void *object)
{
    update_position(object, thief_findGround);
}

/* Sets the puppet's position to the vertical probe result, retaining its original height if the probe misses. */
void groundGenerator_putOnGround(void *object)
{
    update_position(object, groundGenerator_findGround);
}

/* Sets the puppet's position to the vertical probe result, retaining its original height if the probe misses. */
void skyGenerator_putOnGround(void *object)
{
    update_position(object, skyGenerator_findGround);
}

/* Sets the puppet's position to the vertical probe result, retaining its original height if the probe misses. */
void cameraEnemy_putOnGround(void *object)
{
    update_position(object, cameraEnemy_findGround);
}

/* During the robot update, sets the puppet to the probed ground height or keeps its original position if the probe
 * misses. */
void shieldRobot_putOnGround(void *object)
{
    update_position(object, shieldRobot_findGround);
}

/* Sets the puppet to the ground height found within ten units or keeps its position on a miss. */
void srb_putOnGround(void *object)
{
    update_position(object, srb_findGround);
}

/* Moves the puppet to the ground height found within ten units or keeps its position if the probe misses. */
void sufo_putOnGround(void *object)
{
    update_position(object, sufo_findGround);
}

/* During the elephant update, adjusts the model to the ground height found within ten units above or below its position. */
void elephant_putOnGround(void *object)
{
    update_position(object, elephant_findGround);
}
