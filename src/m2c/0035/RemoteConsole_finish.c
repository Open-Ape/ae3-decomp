#include "common.h"

typedef struct Obj4 {
    void (**vt)(struct Obj4 *);
} Obj4;

typedef struct {
    u8 pad0[4];
    u8 m4[0xC];
    u8 m10[0x110];
    u8 m120[1];
} Obj8;

typedef struct {
    u8 pad0[4];
    Obj4 *m4;
    Obj8 *m8;
} Self;

s32 RemoteConnection_close(Obj4 *p);
s32 _ZNSt6vectorISsSaISsEED1Ev(void *p);
void tree_destruct_RemoteCommand(void *p);
s32 vector_destruct_RemoteCommand(void *p);
void operator_delete(void *p);

/* Closes the connection to the development computer and frees the list of commands when the game ends. */
void RemoteConsole_finish(Self *self)
{
    Obj8 *o;

    if (self->m4 != NULL) {
        RemoteConnection_close(self->m4);
        if (self->m4 != NULL) {
            self->m4->vt[7](self->m4);
        }
        self->m4 = NULL;
    }
    o = self->m8;
    if (o != NULL) {
        _ZNSt6vectorISsSaISsEED1Ev(o->m120);
        tree_destruct_RemoteCommand(o->m10);
        vector_destruct_RemoteCommand(o->m4);
        operator_delete(o);
    }
}
