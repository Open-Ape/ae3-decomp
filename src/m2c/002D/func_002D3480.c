#include "common.h"

typedef struct {
    u8 pad[0x20];
    u8 header[0x30];
    u8 body[0x84];
    void *top, *group, *list;
    u16 phase, next;
} Menu;

extern void func_0038D9CC(void *, s32);
extern s32 func_002D3030(void *, void *);
extern void func_002D2EBC(void *, void *, int);
extern s32 func_002D30F0(void *, void *);
extern s32 func_002D2EE8(void *, void *);
extern void func_002D3110(Menu *);
extern void func_002D32F0(Menu *);
extern s32 func_002D3010(void *, void *);
extern s32 func_002D2F7C(void *, void *);
extern int func_0026CC60(void);
extern void func_002D30C4(void *, void *, int);

void func_002D3480(Menu *m)
{
    if ((s16)m->phase < 0) return;
    switch (m->phase) {
    case 0:
        func_0038D9CC(m->group, 8);
        if (func_002D3030(m->top, m->header)) {
            ++m->phase;
            func_002D2EBC(m->list, m->body, 0);
        }
        break;
    case 1:
        func_002D30F0(m->top, m->header);
        func_0038D9CC(m->group, 8);
        if (func_002D2EE8(m->list, m->body)) {
            ++m->phase;
            func_002D3110(m);
        }
        break;
    case 2:
        func_002D32F0(m);
        func_002D30F0(m->top, m->header);
        func_0038D9CC(m->group, 8);
        func_002D3010(m->list, m->body);
        break;
    case 3:
        func_002D30F0(m->top, m->header);
        func_0038D9CC(m->group, 8);
        if (func_002D2F7C(m->list, m->body)) {
            m->phase = m->next;
            func_002D2EBC(m->list, m->body, 0);
        }
        break;
    case 4:
        func_002D30F0(m->top, m->header);
        func_0038D9CC(m->group, 8);
        if (!func_0026CC60()) {
            m->phase = -1;
            func_002D30C4(m->top, m->header, 0);
        }
        break;
    }
}
