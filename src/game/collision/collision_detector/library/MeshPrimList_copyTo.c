#include "common.h"

/* std::uninitialized_copy for MeshPrim: MeshPrimList_insert copies the list into new memory. The fields of MeshPrim are in
 * collision_detector.h; see its copy constructor there. */
typedef struct {
    void **vtable;
    s32 object, shape, attribute;
    u8 include, exclude;
    u8 pad[0xE];
    s128 place[4];
    u8 body[0x20];
} MeshPrim;

void CollisionPrim_construct(u8 *, s32, s32, u8, s32);
void CollisionBody_constructCopy(void *, void *);
extern void *MeshPrim_vtable[];

/* Both callers pass zero in a3. */
MeshPrim *MeshPrimList_copyTo(MeshPrim *first, MeshPrim *end, MeshPrim *out, s32 unused)
{
    MeshPrim *cursor = first;
    if (first != end) {
        MeshPrim *dst = out;
        /* matching device: save the destination before the source. */
        __asm__("" : "+r"(dst) :: "memory");
        /* matching device: keep the saved source separate from the stack cursor. */
        __asm__("" : "+r"(first) :: "memory");
        MeshPrim *src = first;
        do {
            if (dst) {
                CollisionPrim_construct((u8 *)dst, 0, dst->shape, dst->include, dst->attribute);
                dst->place[0] = src->place[0];
                dst->vtable = MeshPrim_vtable;
                dst->place[1] = src->place[1];
                dst->place[2] = src->place[2];
                dst->place[3] = src->place[3];
                CollisionBody_constructCopy(dst->body, src->body);
                dst->exclude = 0;
                dst->include = 0xFF;
            }
            dst++;
            MeshPrim *next = cursor + 1;
            cursor = next;
            /* matching device: retain the stack copy without a volatile store. */
            __asm__("" :: "m"(cursor));
            src = next;
        } while (src != end);
        out = dst;
    }
    return out;
}
