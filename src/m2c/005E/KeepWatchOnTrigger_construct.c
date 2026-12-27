#include "common.h"

extern u8 KeepWatchOnTrigger_vtable[];

/* Sets up the trigger part of an object that watches another one, with its first value and the owner whose names it
 * uses. */
void KeepWatchOnTrigger_construct(u8 *p,u8 flag,int n)
{
    *(void **)p=KeepWatchOnTrigger_vtable; p[4]=flag; ((int *)p)[3]=9;((int *)p)[2]=9; ((int *)p)[4]=0;p[20]=flag;((int *)p)[6]=n;
}
