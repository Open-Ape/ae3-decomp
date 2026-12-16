#include "common.h"

typedef struct Item Item;
typedef struct Service Service;
struct Item {
    struct { s32 (*code)(Item *); } *vt;
};
struct Service {
    struct { void *pad[2]; Item *(*find)(Service *, s128); } *vt;
};
int func_00221644(void);
extern s128 D_0071C140;

s32 func_00382718(void)
{
    Service *service = (Service *)func_00221644();
    Item *item;
    s32 result;
    if (service && (item = service->vt->find(service, D_0071C140))) {
        if (item->vt->code(item) == 0x16 || item->vt->code(item) == 0x15 ||
            (result = item->vt->code(item), result == 0x11)) {
            result = 0;
        } else {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}
