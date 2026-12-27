#include "common.h"

/* Socket fields inferred from the send and receive calls. */
typedef struct {
    u8 active;
    u8 pad01[3];
    s32 sock;
    s32 sendLeft;
    s32 recvLen;
    u8 *sendPtr;
    u8 *recvBuf;
    s32 result;
} Conn;

void deci2_noteEvent(void *, s32);
int sceDeci2ExRecv(int s, void *buf, unsigned short len);
int sceDeci2ExSend(int s, void *buf, unsigned short len);

/* Logs each DECI2 event and processes receive and send requests, completion notices and errors for the debug connection. */
/* matching device: volatile preserves the full-width counter reads and reloads. */
void deci2_onEvent(s32 event, s32 size, volatile Conn *c)
{
    s32 n;

    deci2_noteEvent((void *)c, event);
    switch (event) {
    case 1:
        if ((u32)(c->recvLen + size) > 0x400) {
            c->result = -1;
            break;
        }
        {
            s32 len = c->recvLen;

            n = sceDeci2ExRecv(c->sock, c->recvBuf + len, size);
        }
        if (n < 0)
            c->result = -1;
        c->recvLen += n;
        break;
    case 2:
        c->result = c->recvLen;
        c->recvLen = 0;
        break;
    case 3:
        {
            s32 left = c->sendLeft;
            u8 *p = c->sendPtr;
            s32 sock = c->sock;
            /* matching device: narrow the length after loading the socket. */
            asm("" : "+r"(left) : "r"(sock));
            n = sceDeci2ExSend(sock, p, left);
        }
        if (n < 0) {
            c->result = -1;
            break;
        }
        {
            u8 *p = c->sendPtr;
            s32 left = c->sendLeft;

            p += n;
            left -= n;
            /* matching device: finish both updates before the pointer store. */
            asm("" : "+r"(p) : "r"(left));
            c->sendPtr = p;
            c->sendLeft = left;
        }
        break;
    case 4:
        c->active = 0;
        if (c->sendLeft != 0)
            c->result = -1;
        break;
    case 5:
        break;
    case 6:
    default:
        c->result = -1;
        break;
    }
}
