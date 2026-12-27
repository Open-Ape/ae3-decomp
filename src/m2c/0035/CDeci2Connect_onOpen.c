#include "common.h"

/* matching device: volatile handle field; retail re-reads it after the store */
typedef struct { s32 f0; volatile s32 f4; } D;
extern D D_00742308;
s32 sceDeci2Open(u16, void *, void (*)(void));
void deci2_onEvent(void);
void RemoteConnection_setFailed(void *);

/* Opens the link to the development computer; if that fails the connection is marked as failed. */
void CDeci2Connect_onOpen(void *p) {
    D *d = &D_00742308;
    d->f4 = sceDeci2Open(0xE000, d, deci2_onEvent);
    if (d->f4 <= 0) {
        RemoteConnection_setFailed(p);
    }
}
