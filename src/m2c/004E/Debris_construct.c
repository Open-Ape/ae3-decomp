#include "common.h"



/* Prepares a loose piece of an enemy with its kind, position and pivot; it does not move until it is launched. */
void Debris_construct(u8 *p,int a,u128 x,u128 unused,u128 y)
{
    *(int *)(p+72)=a; *(u128 *)p=x; *(u128 *)(p+48)=y;  *(int *)(p+80)=*(int *)(p+76)=0; p[88]=0;
}
