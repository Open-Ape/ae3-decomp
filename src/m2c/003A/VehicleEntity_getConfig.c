#include "common.h"

/* The lookup copies two quadwords for each type before caching its result. */
typedef struct { u128 a, b; } Name;
typedef struct { u8 pad[0x58]; s32 type; u8 gap[0x2A4]; void *cached; } Object;

extern Name D_0071FD90, D_0071FDB0, D_0071FDD0, D_0071FDF0, D_0071FE10;
void *ExdbVehicleConfig_getTypeName(void);
void *configPool_findTable(const Name *, void *);
void *ExdbVehicleConfig_findRow(void *, const Name *);

/* Row with health and costume factors of this kind of vehicle; it is searched only at the first call. */
void *VehicleEntity_getConfig(Object *p)
{
    void *result;
    if (p->cached)
        return p->cached;

    void *owner = configPool_findTable(&D_0071FE10, ExdbVehicleConfig_getTypeName());
    Name name;
    result = 0;
    switch (p->type) {
    case 0:
        name = D_0071FD90;
        result = ExdbVehicleConfig_findRow(owner, &name);
        break;
    case 1:
        name = D_0071FDD0;
        result = ExdbVehicleConfig_findRow(owner, &name);
        break;
    case 2:
        name = D_0071FDB0;
        result = ExdbVehicleConfig_findRow(owner, &name);
        break;
    case 3:
        name = D_0071FDF0;
        result = ExdbVehicleConfig_findRow(owner, &name);
        break;
    }
    p->cached = result;
    return result;
}
