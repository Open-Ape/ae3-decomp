/*
# _____     ___ ____     ___ ____
#  ____|   |    ____|   |        | |____|
# |     ___|   |____ ___|    ____| |    \    PS2DEV Open Source Project.
#-----------------------------------------------------------------------
# (C)2001, Gustavo Scotti (gustavo@scotti.com)
# (c) 2003 Marcus R. Brown (mrbrown@0xd6.org)
# Licenced under Academic Free License version 2.0
# Review ps2sdk README & LICENSE files for further details.
*/
/* RPC structure declarations adapted from ps2sdk sifrpc-common.h, copyright ps2dev. */
#include "common.h"
typedef void *(*SifRpcFunc_t)(int, void *, int);

typedef struct t_SifRpcServerData
{
    int sid; /* 04	00 */

    SifRpcFunc_t func; /* 05	01 */
    void *buf;         /* 06	02 */
    int size;          /* 07	03 */

    SifRpcFunc_t cfunc; /* 08	04 */
    void *cbuf;         /* 09	05 */
    int size2;          /* 10	06 */

    struct t_SifRpcClientData *client; /* 11	07 */
    void *pkt_addr;                    /* 12	08 */
    int rpc_number;                    /* 13	09 */

    void *recvbuf; /* 14	10 */
    int rsize;     /* 15	11 */
    int rmode;     /* 16	12 */
    int rid;       /* 17	13 */

    struct t_SifRpcServerData *link; /* 18	14 */
    struct t_SifRpcServerData *next; /* 19	15 */
    struct t_SifRpcDataQueue *base;  /* 20	16 */
} SifRpcServerData_t;

typedef struct t_SifRpcDataQueue
{
    int thread_id,                   /* 00 */
        active;                      /* 01 */
    struct t_SifRpcServerData *link, /* 02 */
        *start,                      /* 03 */
        *end;                        /* 04 */
    struct t_SifRpcDataQueue *next;  /* 05 */
} SifRpcDataQueue_t;

struct rpc_data
{
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unused1;
    int unused2;
    u8 *rdata_table;
    int rdata_table_len;
    u8 *client_table;
    int client_table_len;
    int rdata_table_idx;
    void *active_queue;
} __attribute__((aligned(64)));

extern struct rpc_data _sif_rpc_data;

int DIntr(void);
int EIntr(void);
int SleepThread(void);
void sceSifExecRequest(SifRpcServerData_t *sd);

void sceSifSetRpcQueue(SifRpcDataQueue_t *qd, int thread_id)
{
    SifRpcDataQueue_t *queue = NULL;

    DIntr();

    qd->thread_id = thread_id;
    qd->active    = 0;
    qd->link      = NULL;
    qd->start     = NULL;
    qd->end       = NULL;
    qd->next      = NULL;

    if (_sif_rpc_data.active_queue == NULL) {
        _sif_rpc_data.active_queue = qd;
    } else {
        queue = _sif_rpc_data.active_queue;

        while (queue->next != NULL)
            queue = queue->next;

        queue->next = qd;
    }

    EIntr();
}

void sceSifRegisterRpc(SifRpcServerData_t *sd, int sid, SifRpcFunc_t func, void *buf,
    SifRpcFunc_t cfunc, void *cbuf, SifRpcDataQueue_t *qd)
{
    SifRpcServerData_t *server;

    DIntr();

    sd->next  = NULL;
    sd->link  = NULL;
    sd->sid   = sid;
    sd->func  = func;
    sd->buf   = buf;
    sd->cfunc = cfunc;
    sd->cbuf  = cbuf;
    sd->base  = qd;

    if (qd->link == NULL) {
        qd->link = sd;
    } else {
        server = qd->link;
        while (server->link != NULL) {
            server = server->link;
        }

        server->link = sd;
    }

    EIntr();
}

SifRpcServerData_t *sceSifRemoveRpc(SifRpcServerData_t *sd, SifRpcDataQueue_t *qd)
{
    SifRpcServerData_t *server;

    DIntr();

    if ((server = qd->link) == sd) {
        qd->link = server->link;
    } else {
        while (server != NULL) {
            if (server->link == sd) {
                server->link = sd->link;
                break;
            }

            server = server->link;
        }
    }

    EIntr();

    return server;
}

SifRpcDataQueue_t *sceSifRemoveRpcQueue(SifRpcDataQueue_t *qd)
{
    SifRpcDataQueue_t *queue;

    DIntr();

    if ((queue = _sif_rpc_data.active_queue) == qd) {
        _sif_rpc_data.active_queue = queue->next;
    } else {
        while (queue != NULL) {
            if (queue->next == qd) {
                queue->next = qd->next;
                break;
            }

            queue = queue->next;
        }
    }

    EIntr();

    return queue;
}

SifRpcServerData_t *sceSifGetNextRequest(SifRpcDataQueue_t *qd)
{
    SifRpcServerData_t *sd;

    DIntr();

    sd = qd->start;
    if (sd == NULL) {
        qd->active = 0;
    } else {
        qd->active = 1;
        qd->start  = sd->next;
    }

    EIntr();

    return sd;
}

void sceSifRpcLoop(SifRpcDataQueue_t *qd)
{
    while (1) {
        SifRpcServerData_t *sd;

        while ((sd = sceSifGetNextRequest(qd)))
            sceSifExecRequest(sd);

        SleepThread();
    }
}
