/* matching device: -fforce-addr keeps the dimension outputs in separate registers */
#include "common.h"

typedef struct {
    u8 pad[0x64];
    f32 left, top, right, bottom;
} Sprite;
typedef struct {
    Sprite *sprite;
    u8 pad[20];
} Slot;
typedef struct {
    u8 pad[8];
    Slot *slots;
} Group;
typedef struct {
    u8 pad[0x20];
    char name[0x20];
    u8 pad40[0x48];
    f32 left, top, right, bottom;
} Image;

s32 *func_0028A31C(void);
s32 func_0038E4E0(Group *, s32);
s32 func_0028A508(s32 *, const char *);
void func_0028A554(s32 *, s32, s32 *, s32 *);

void func_0038F6A8(Group *g, s32 index, f32 top, f32 bottom, f32 left, f32 right)
{
    s32 width, height;
    s32 *mgr = func_0028A31C();
    Image *img = (Image *)func_0038E4E0(g, index);
    func_0028A554(mgr, func_0028A508(mgr, img->name), &width, &height);
    Sprite *sprite = g->slots[index].sprite;
    f32 leftUV = img->left + 0.004f;
    f32 topUV = img->top + 0.004f;
    f32 rightUV = img->right - 0.004f;
    f32 bottomUV = img->bottom - 0.004f;
    sprite->left = leftUV + left / width;
    sprite->top = topUV + top / height;
    sprite->right = rightUV - right / width;
    sprite->bottom = bottomUV - bottom / height;
}
