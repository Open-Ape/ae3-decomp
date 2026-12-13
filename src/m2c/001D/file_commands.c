/* FILE3 uses fixed 32-byte command packets. Request status is also written
 * by the SIF0 handler. Keep the EE stores to shared memory in order. */
typedef unsigned char u8;
typedef struct {
    int magic, id;
    volatile unsigned offset:25;
    volatile u8 opcode:6;
    volatile u8 done:1;
    volatile int result;
} Request;
typedef struct {
    u8 pad[0x2C];
    u8 flags;
    int active;
    Request slots[16];
} __attribute__((aligned(64))) FileControl;
typedef struct {
    int size, opcode;
    Request * volatile client;
    int id;
    int args[4];
} Packet;
extern int DIntr(void);
extern void func_0043FBF0(void);
extern Packet *func_001DB9A4(FileControl *, int);
extern void func_004C594C(Request *);
extern void func_004363D8(void *, void *);

int func_001DBEC4(FileControl *self, Request *r, int a)
{
    int enabled = DIntr();
    Packet *p = func_001DB9A4(self, 32);
    if (!p) {
        if (enabled) func_0043FBF0();
        return 0;
    }
    func_004C594C(r);
    r->opcode = 4;
    p->size = 32;
    p->opcode = 4;
    p->client = r;
    p->id = r->id;
    p->args[0] = a;
    func_004363D8(p, (char *)p + 31);
    if (enabled) func_0043FBF0();
    return 1;
}
int func_001DBF94(FileControl *self, Request *r)
{
    int enabled = DIntr();
    Packet *p = func_001DB9A4(self, 32);
    if (!p) {
        if (enabled) func_0043FBF0();
        return 0;
    }
    r->opcode = 5;
    p->size = 32;
    p->opcode = 5;
    p->client = r;
    p->id = r->id;
    func_004363D8(p, (char *)p + 31);
    if (enabled) func_0043FBF0();
    return 1;
}
int func_001DC044(FileControl *self, Request *r, int a, int b, int c)
{
    int enabled = DIntr();
    Packet *p = func_001DB9A4(self, 32);
    if (!p) {
        if (enabled) func_0043FBF0();
        return 0;
    }
    func_004C594C(r);
    r->opcode = 6;
    p->size = 32;
    p->opcode = 6;
    p->client = r;
    p->id = r->id;
    p->args[0] = a;
    p->args[1] = b;
    p->args[2] = c;
    func_004363D8(p, (char *)p + 31);
    if (enabled) func_0043FBF0();
    return 1;
}
static inline int submit_transfer(FileControl *self, Request *r, int handle, int buffer, int bytes, u8 option, int opcode)
{
    int enabled = DIntr();
    Packet *p = func_001DB9A4(self, 32);
    if (!p) {
        if (enabled) func_0043FBF0();
        return 0;
    }
    func_004C594C(r);
    r->opcode = opcode;
    p->size = 32;
    p->opcode = opcode;
    p->client = r;
    /* Publish the buffer address after the client pointer. */
    *(volatile int *)&p->args[1] = buffer;
    p->id = r->id;
    p->args[0] = handle;
    p->args[2] = bytes;
    p->args[3] = option != 0;
    func_004363D8(p, (char *)p + 31);
    if (enabled) func_0043FBF0();
    return 1;
}

int func_001DC134(FileControl *self, Request *r, int handle, int buffer, int bytes, u8 option)
{
    return submit_transfer(self, r, handle, buffer, bytes, option, 7);
}

int func_001DC238(FileControl *self, Request *r, int handle, int buffer, int bytes, u8 option)
{
    return submit_transfer(self, r, handle, buffer, bytes, option, 8);
}

extern int func_001DBA64(FileControl *);

int func_001DCBA4(FileControl *table, int *outIndex, int arg2, int arg3, int arg4)
{
    int index = func_001DBA64(table);
    int result = 0;
    *outIndex = index;
    if (index >= 0)
        result = func_001DC044(table, &table->slots[index], arg2, arg3, arg4);
    return result;
}

int func_001DCC30(FileControl *table, int *outIndex, int arg2, int arg3, int arg4, unsigned char arg5)
{
    int index = func_001DBA64(table);
    int result = 0;
    *outIndex = index;
    if (index >= 0)
        result = func_001DC134(table, &table->slots[index], arg2, arg3, arg4, arg5);
    return result;
}

int func_001DC498(FileControl *self, Request *r, int a, int b)
{
    int enabled = DIntr();
    Packet *p = func_001DB9A4(self, 32);
    if (!p) {
        if (enabled) func_0043FBF0();
        return 0;
    }
    func_004C594C(r);
    r->opcode = 13;
    p->size = 32;
    p->opcode = 13;
    p->client = r;
    p->id = r->id;
    p->args[0] = a;
    p->args[1] = b;
    func_004363D8(p, (char *)p + 31);
    if (enabled) func_0043FBF0();
    return 1;
}
