#include "game/vehicles/VehicleEntity_robot.h"
typedef struct { char data[0x70]; } Entry;

extern char VehicleEntity_robot_vtable[];
extern void cameras_remove(void *);
extern void Puppet_destruct(void *);
extern void RobotHud_destruct(void *);
extern void RobotJet_destruct(Entry *);
extern void EntityHandle_destruct(void *);
extern void VehicleEntity_destruct_base(VehicleEntity_robot *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(VehicleEntity_robot *p)
{
    Entry *end;
    void *item;

    p->vtable = VehicleEntity_robot_vtable;
    cameras_remove(p->camera);
    if ((item = p->model)) {
        Puppet_destruct(item);
        _ZdlPv(item);
    }
    if ((item = p->spark)) {
        RobotHud_destruct(item);
        _ZdlPv(item);
    }
    _ZdlPv(p->buffer);
    if ((Entry *)p->parts) {
        end = (Entry *)p->parts + 7;
        for (;;) {
            if ((Entry *)p->parts == end)
                break;
            RobotJet_destruct(--end);
        }
    }
    EntityHandle_destruct((char *)&p->target);
    VehicleEntity_destruct_base(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

/* Destructor for derived classes: frees the camera, the model, the display and the jets of the robot. */
void VehicleEntity_robot_destruct_base(VehicleEntity_robot *p)
{
    destroy(p);
}

/* Destructor of the robot: frees its camera, model, display and jets. */
void VehicleEntity_robot_destruct(VehicleEntity_robot *p)
{
    destroy(p);
}

/* Destructor of the robot that also frees its memory. */
void VehicleEntity_robot_delete(VehicleEntity_robot *p)
{
    destroy(p);
    _ZdlPv(p);
}
