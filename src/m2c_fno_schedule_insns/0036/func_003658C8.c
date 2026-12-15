/* matching device: -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

typedef struct { u8 *data; u8 pad[0xC]; char flag; } State;
extern State *D_00698028;
extern void *D_00697D4C;
extern u8 D_0072BFB4;
void func_0035B9D4(void *, const char *);

void func_003658C8(void)
{
    State *s = D_00698028;
    int i;
    u8 *v = s->data;
    /* matching device: clear the flag after loading the buffer pointer */
    asm("sb $0,%0" : "=m"(s->flag) : "r"(v));
    i = ((int *)v)[-3];
    /* matching device: keep the fill byte in t7 */
    register u8 value asm("$15") = D_0072BFB4;
    asm("" : "+r"(value));
    v[i] = value;
    func_0035B9D4(D_00697D4C, (char *)s->data);
}
