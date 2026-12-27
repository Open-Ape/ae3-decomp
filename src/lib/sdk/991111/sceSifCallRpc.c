typedef void (*sceSifEndFunc)(void *);

typedef struct {
    void *paddr;
    unsigned int pid;
    int tid;
    unsigned int mode;
} sceSifRpcData;

typedef struct {
    sceSifRpcData rpcd;
    unsigned int command;
    void *buff;
    void *gp;
    sceSifEndFunc func;
    void *para;
    void *serve;
} sceSifClientData;

/* RPC call packet. The fields after rpc_id are all pointer-typed: with strict aliasing
 * that keeps the stores in source order and the bd->serve load after them, as retail does. */
typedef struct {
    unsigned int hdr[4];
    int rec_id;
    void *pkt_addr;
    int rpc_id;
    void *client;
    void *fno;
    void *ssize;
    void *receive;
    void *rsize;
    void *rmode;
    void *serve;
} RpcCallPkt;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};

extern char D_0072B5B8[];
extern char _sif_rpc_data[];

void *_sceRpcGetPacket(void *);
void _sceRpcFreePacket(void *);
unsigned int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
void sceSifWriteBackDCache(void *, int);
int CreateSema(struct SemaParam *);
int DeleteSema(int);
int WaitSema(int);

int sceSifCallRpc(sceSifClientData *bd, unsigned int fno, unsigned int mode, void *send, int ssize,
                  void *receive, int rsize, sceSifEndFunc end_func, void *end_param)
{
    RpcCallPkt *rpc;
    struct SemaParam sp;
    void *gp;

    rpc = _sceRpcGetPacket(_sif_rpc_data);
    if (rpc == 0)
        return -1;

    bd->para = end_param;
    bd->rpcd.pid = rpc->rpc_id;
    bd->rpcd.paddr = rpc;
    bd->func = end_func;
    /* retail copies $gp through a register (move v0,gp), as _request_end.c does */
    __asm__ volatile("move %0,$gp" : "=r"(gp));
    bd->gp = gp;

    rpc->fno = (void*)fno;
    rpc->ssize = (void*)ssize;
    rpc->receive = receive;
    rpc->rsize = (void*)rsize;
    rpc->pkt_addr = rpc;
    rpc->serve = bd->serve;
    rpc->client = bd;

    if (!(mode & 2)) {
        if (send == receive) {
            sceSifWriteBackDCache(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0)
                sceSifWriteBackDCache(send, ssize);
            if (rsize > 0)
                sceSifWriteBackDCache(receive, rsize);
        }
    }

    if (mode & 1) {
        if (end_func == 0)
            rpc->rmode = (void *)0;
        else
            rpc->rmode = (void *)1;
        bd->rpcd.tid = -1;
        if (sceSifSendCmd(0x8000000A, rpc, 0x40, send, bd->buff, ssize))
            return 0;
        _sceRpcFreePacket(rpc);
        return -2;
    }

    sp.initCount = 0;
    sp.maxCount = 1;
    sp.option = (unsigned int)D_0072B5B8;
    bd->rpcd.tid = CreateSema(&sp);
    if (bd->rpcd.tid < 0) {
        _sceRpcFreePacket(rpc);
        return -3;
    }
    rpc->rmode = (void *)1;
    if (sceSifSendCmd(0x8000000A, rpc, 0x40, send, bd->buff, ssize) == 0) {
        DeleteSema(bd->rpcd.tid);
        _sceRpcFreePacket(rpc);
        return -2;
    }
    WaitSema(bd->rpcd.tid);
    DeleteSema(bd->rpcd.tid);
    return 0;
}
