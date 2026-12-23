#include "common.h"
#include "m2c_macros.h"

typedef struct { s32 *vtable; void *owner; } Callback;
typedef struct { void **object; u32 id; } Entry;
typedef struct { Entry *entries; s32 count; u8 active; } List;
typedef void (*Visit)(void **, s32, s32, u32, s128);

s32 func_00207694(void *, u32);
void func_002771C4(void *, s32);
s32 func_00277D0C(void *, const void *, s128 *);
void func_0028552C(void *, s128, f32, void *, u8);
void func_00441F40(void *);
void func_0044BE94(s32 *);
s32 *func_004A06CC(void);
extern s32 D_006AAEC0;

/* matching device: --param max-pending-list-length=7 keeps the callback and virtual call in order. */
/* The local callback and list layouts follow the stack accesses. */
s32 func_0019398C(void *self)
{
    Callback callback;
    s128 matrix[4];
    List list;
    s32 i;

    callback.vtable = &D_006AAEC0;
    callback.owner = self;
    func_002771C4(M2C_FIELD(self, void **, 0x2C), (s32)&callback);
    func_00441F40(matrix);
    if (M2C_FIELD(self, u8 *, 0x751) &&
        func_00277D0C(M2C_FIELD(self, void **, 0x2C), func_004A06CC(), matrix)) {
        func_0028552C(&list, matrix[3], 5.0f, M2C_FIELD(self, void **, 4), 1);
        for (i = 0; i < list.count; i++) {
            void **object = list.entries[i].object;
            s32 type = func_00207694(object, list.entries[i].id);
            s32 visit = 0;
            switch (type) {
            case 0:
                visit = M2C_FIELD(self, s32 *, 0x738) == 0;
                break;
            case 10:
                visit = M2C_FIELD(self, s32 *, 0x738) == 1;
                break;
            case 9:
                visit = M2C_FIELD(self, s32 *, 0x738) == 2;
                break;
            }
            if (visit) {
                s32 owner = M2C_FIELD(self, s32 *, 4);
                u32 id = list.entries[i].id;
                M2C_FIELD(*object, Visit *, 0x14)(object, owner, 0, id, matrix[3]);
            }
        }
        func_0044BE94((s32 *)&list);
    }
    return 0;
}
