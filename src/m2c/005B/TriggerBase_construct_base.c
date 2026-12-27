#include "common.h"

extern u8 Trigger_vtable[];

/* Sets up the common part of a trigger: whether it is on, two equal numbers of unclear meaning (9 for the alert
 * trigger) and a value with fraction. */
void TriggerBase_construct_base(u8 *p,int a,int b,f32 x)
{
    *(void **)p=Trigger_vtable;p[4]=a;((f32 *)p)[4]=x;((int *)p)[2]=((int *)p)[3]=b;
}
