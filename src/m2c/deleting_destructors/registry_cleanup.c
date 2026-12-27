/* matching device: -fno-optimize-sibling-calls */
#include "common.h"

extern void _ZdlPv(void *);

extern void Sg2Sequence_close(int);
extern void FileBuffer_destruct(void *);
extern void StateStack_destruct(void *);

/* Frees the state of a music task; for music from a single .mid file it also closes the sequence and frees the file. */
void BgmTaskState_destruct(void **owner) {
    if (owner[5]) {
        int handle = (int)owner[3];
        void *obj;
        if (handle != -1) Sg2Sequence_close(handle);
        obj = owner[5];
        if (obj) {
            FileBuffer_destruct(obj);
            _ZdlPv(obj);
        }
        owner[5] = 0;
    }
    StateStack_destruct(owner+1);
}
