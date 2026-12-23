typedef struct {
    int status;
    void *func;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
} ThreadParam;

typedef struct {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

extern int D_006A1788;
extern int D_00769B90;
extern int D_00769B98[2];
extern char D_0072B330[];
extern char D_00769790[];
extern char D_00734070[];
void topThread(void *);

int CreateThread(ThreadParam *);
int CreateSema(SemaParam *);
int DeleteSema(int);
int StartThread(int, void *);
int GetThreadId(void);
int ChangeThreadPriority(int, int);

int InitThread(void)
{
    ThreadParam tp;
    SemaParam sp;

    if (D_006A1788 > 0)
        return -1;
    sp.maxCount = 0xFF;
    sp.initCount = 0;
    sp.option = (unsigned int)D_0072B330;
    D_00769B90 = CreateSema(&sp);
    if (D_00769B90 < 0)
        return -1;
    tp.func = topThread;
    tp.stack = D_00769790;
    tp.stackSize = 0x400;
    tp.gpReg = D_00734070;
    tp.initPriority = 0;
    tp.option = (unsigned int)D_0072B330;
    D_006A1788 = CreateThread(&tp);
    if (D_006A1788 < 0) {
        DeleteSema(D_00769B90);
        return -1;
    }
    D_00769B98[0] = 0;
    D_00769B98[1] = 0;
    StartThread(D_006A1788, D_00769B98);
    ChangeThreadPriority(GetThreadId(), 1);
    return D_006A1788;
}
