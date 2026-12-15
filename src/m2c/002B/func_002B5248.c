#include "common.h"

typedef struct { s32 unk00; u8 count; } List;
typedef struct {
    List *list;
    s32 pad04[6];
    u8 enabled;
    s32 unk20;
    u8 active;
    f32 value;
    f32 pad2C[5];
    u64 mask, skip, flags, perItem;
} Group;

void func_0038DAC8(Group *, s32, s32);
void func_0038DA38(Group *, s32, s32);
void func_0038F180(Group *, s32, f32);
void func_0038F10C(Group *, f32);
void func_0038F440(Group *, s32, f32);
void func_0038F3CC(Group *, f32);
void func_0038F5D4(Group *, s32, f32);
void func_0038F560(Group *, f32);
void func_0038F8EC(Group *, s32, f32, f32, f32);
void func_0038F858(Group *, f32, f32, f32);

void func_002B5248(Group *p)
{
    s32 i;
    if (p->enabled && p->active) {
        if (p->list->count) {
            i = 0;
            do {
                if (p->mask & (1ULL << i))
                    func_0038DAC8(p, i, 8);
                else
                    func_0038DA38(p, i, 8);
                i++;
            } while (i < p->list->count);
        }
        if (!(p->flags & 1)) {
            if ((u8)(p->perItem & 1)) {
                for (i = 0; i < p->list->count; i++) {
                    if (!(p->skip & (1ULL << i)))
                        func_0038F180(p, i, p->value);
                }
            } else {
                func_0038F10C(p, p->value);
            }
        }
        if (!(p->flags & 2)) {
            if (p->perItem & 2) {
                for (i = 0; i < p->list->count; i++) {
                    if (!(p->skip & (1ULL << i)))
                        func_0038F440(p, i, p->value);
                }
            } else {
                func_0038F3CC(p, p->value);
            }
        }
        if (!(p->flags & 4)) {
            if (p->perItem & 4) {
                for (i = 0; i < p->list->count; i++) {
                    if (!(p->skip & (1ULL << i)))
                        func_0038F5D4(p, i, p->value);
                }
            } else {
                func_0038F560(p, p->value);
            }
        }
        if (!(p->flags & 8)) {
            if (p->perItem & 8) {
                for (i = 0; i < p->list->count; i++) {
                    if (!(p->skip & (1ULL << i)))
                        func_0038F8EC(p, i, p->value, 1.0f, 1.0f);
                }
            } else {
                func_0038F858(p, p->value, 1.0f, 1.0f);
            }
        }
    }
}
