#include "common.h"

typedef struct {
    void *table;
    int value;
} Message;
extern u8 RobotTargetFinder_vtable[];
void entities_forEach(Message *);

/* Searches all entities for the target of the robot when the player gets in. */
void VehicleEntity_robot_findTarget(int x)
{
    Message m;
    m.table = RobotTargetFinder_vtable;
    m.value = x;
    entities_forEach(&m);
}
