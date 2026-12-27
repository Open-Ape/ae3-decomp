#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/entity/PlatformEntity.h"

/* Layouts inferred from the two adjacent keys and the virtual calls. */
typedef struct { u128 lo, hi; } Key;
typedef struct Source Source;
struct Source { f32 (**vt)(Source *); };
Entity *entities_findByName(const Key *);
f32 Animator_getLength(s32, s32);
void ValueInterface_reqLimX(void *, f32, f32);
extern s128 D_0071ACB0; /* Limits the values of the objects that drive path and animation of the platform to the length of each; called before
 * the first picture. */
/* "ValueIfc" */

void PlatformEntity_limitValueSources(PlatformEntity *self)
{
    s32 empty = 0;
    s32 low = emptyNameAsm4(*(s128 *)&self->settings.f1D0);
    const Key *first = &self->settings.f1D0;
    if (low)
        empty = emptyNameAsm4(*(s128 *)((u8 *)&self->settings.f1D0 + 16)) != 0;

    ValuePart *left = NULL;
    if (!(empty & 0xFF)) {
        Entity *entry = entities_findByName(first);
        if (entry)
            left = entry->vtable->query(entry, D_0071ACB0);
    }
    if (left) {
        Source *source = **(Source ***)&self->pathMotion;
        ValueInterface_reqLimX(left, 0.0f, source->vt[6](source));
    }

    const Key *second = &self->settings.animationSource;
    s32 otherEmpty = 0;
    s32 otherLow = emptyNameAsm4(*(s128 *)&self->settings.animationSource);
    if (otherLow)
        otherEmpty = emptyNameAsm4(*(s128 *)((u8 *)&self->settings.animationSource + 16)) != 0;

    /* matching device: preserve the second result across the handle call. */
    register ValuePart *right asm("s0") = NULL;
    if (!(otherEmpty & 0xFF)) {
        Entity *entry = entities_findByName(second);
        if (entry)
            right = entry->vtable->query(entry, D_0071ACB0);
    }
    if (right)
        ValueInterface_reqLimX(right, 0.0f, Animator_getLength(M2C_FIELD(self->model, s32 *, 0xFC), 0));
}
