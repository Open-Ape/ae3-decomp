/* Diagnostic draft only. See NOTE.md. */
#include "common.h"
typedef struct { int id, handle, flip; f32 level; s32 a, b; } Mixer;
extern void func_0038D9CC(int,int);
extern void func_0038DC78(int,int,int,f32);
extern void func_0038C618(int,f32,f32);
extern void func_0038C6B4(int);
void func_0038CCB0(Mixer *m)
{
    func_0038D9CC(m->handle,8);
    if (!m->flip) {
        func_0038DC78(m->handle,m->a,0,m->level);
        func_0038DC78(m->handle,m->b,0,m->level*0.5f);
    } else {
        func_0038DC78(m->handle,m->a,0,m->level*0.5f);
        func_0038DC78(m->handle,m->b,0,m->level);
    }
    func_0038C618(m->id,m->level,1.0f);
    func_0038C6B4(m->id);
}
