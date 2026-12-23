typedef struct {
    unsigned short len;
    unsigned short rsvd;
    unsigned short proto;
    char src;
    char dst;
} Deci2Hdr;

typedef struct {
    Deci2Hdr deci2;
    int tty;
    char data[256];
} TtyPkt;

typedef struct {
    int socket;
    int len;
    int unk8;
    int wait;
    TtyPkt *pkt;
} TtyState;

extern volatile TtyState D_0076A110;
extern TtyPkt D_0076A140;

int DIntr(void);
int EIntr(void);
int sceDeci2ReqSend(int s, char dest);
void sceDeci2Poll(int s);

int sceTtyWrite(const char *buf, int len)
{
    int i;
    int n;
    int oldei;
    char *p;
    TtyPkt *pkt;

    n = 0;
    i = 0;
    if (D_0076A110.wait != 0)
        return -1;
    oldei = DIntr();
    pkt = (TtyPkt *)((unsigned int)&D_0076A140 | 0x20000000);
    D_0076A110.wait = 1;
    D_0076A110.pkt = pkt;
    p = pkt->data;
    while (len-- != 0) {
        if (*buf == '\n') {
            *p++ = '\r';
            if (++i >= 256)
                break;
        }
        *p++ = *buf++;
        n++;
        if (++i >= 256)
            break;
    }
    D_0076A110.len = i + 12;
    pkt->deci2.len = D_0076A110.len;
    if (sceDeci2ReqSend(D_0076A110.socket, pkt->deci2.dst) < 0) {
        D_0076A110.wait = 0;
        if (oldei)
            EIntr();
        return -1;
    }
    while (D_0076A110.wait)
        sceDeci2Poll(D_0076A110.socket);
    if (oldei)
        EIntr();
    return n;
}
