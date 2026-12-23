typedef unsigned int u32;

typedef struct {
    int command;
    void *buff;
    void *cbuff;
    int mode;
    int pad[5];
    int serve;
    int pad2[2];
} sceSifClientData;

struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    u32 attr;
    u32 option;
};

extern int D_0069E60C;
extern int D_0069E610;
extern sceSifClientData D_00758080;
extern int D_00758100[];
extern int D_00759640[];
extern char D_00728928[];
extern char D_00728938[];
extern char D_00728950[];
extern char D_00728968[];
extern char D_00728990[];

int CreateSema(struct SemaParam *);
int DeleteSema(int);
int SignalSema(int);
int WaitSema(int);
int sceMcSync(int, int *, int *);
int sceSifInitRpc(int);
int sceSifBindRpc(sceSifClientData *, u32, int);
int sceSifCallRpc(sceSifClientData *, u32, u32, void *, int, void *, int, void *, void *);
void scePrintf(const char *, ...);

int sceMcInit(void)
{
    struct SemaParam sp;
    int i = 0;
    int j;
    int ret;

    if (D_0069E60C < 0) {
        sp.initCount = 1;
        sp.option = (u32)D_00728928;
        sp.maxCount = 1;
        D_0069E60C = CreateSema(&sp);
        if (D_0069E60C == -1)
            return -101;
        sp.maxCount = 1;
        sp.initCount = 0;
        sp.option = (u32)D_00728938;
        D_0069E610 = CreateSema(&sp);
        if (D_0069E610 == -1) {
            DeleteSema(D_0069E60C);
            D_0069E60C = -1;
            return -101;
        }
    }

    sceMcSync(0, 0, 0);
    WaitSema(D_0069E60C);
    sceSifInitRpc(0);

    while (1) {
        if (sceSifBindRpc(&D_00758080, 0x80000400, 0) < 0) {
            scePrintf(D_00728950);
            while (1)
                ;
        }
        if (D_00758080.serve != 0)
            break;
        for (j = 0; j < 0x100000; j++)
            ;
        if (++i >= 0x200) {
            scePrintf(D_00728950);
            return -91;
        }
    }

    ret = sceSifCallRpc(&D_00758080, 0xFE, 0, D_00758100, 0x30, D_00759640, 0xC, 0, 0);
    SignalSema(D_0069E60C);
    if (ret < 0) {
        D_00758080.serve = 0;
        return -91;
    }
    if (D_00759640[1] < 0x20A) {
        scePrintf(D_00728968);
        D_00758080.serve = 0;
        return -120;
    }
    if (D_00759640[2] < 0x20E) {
        scePrintf(D_00728990);
        D_00758080.serve = 0;
        return -121;
    }
    return D_00759640[0];
}
