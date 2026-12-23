typedef struct {
    int data[0x28 / 4];
} SifRpcClientData;

typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} sceCdlFILE;

typedef struct {
    sceCdlFILE fileinfo;
    char name[256];
    void *dest;
    int layer;
} SearchFileBuf;

extern void *memcpy(void *, const void *, unsigned int);
extern int cmd_sem_init(void);
extern int PollSema(int);
extern int SignalSema(int);
extern int sceCdSync(int);
extern void sceSifInitRpc(int);
extern int sceSifBindRpc(SifRpcClientData *, unsigned int, int);
extern int sceSifCallRpc(SifRpcClientData *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);
extern void scePrintf(const char *, ...);

extern int D_0069A510;
extern int D_0069A51C;
extern volatile int D_0069A528;
extern int D_0069A54C;
extern SearchFileBuf D_00746000;
extern int D_00746140;
extern SifRpcClientData D_00746180;
extern char D_007218D8[];
extern char D_007218F8[];
extern char D_00721910[];
extern char D_00721920[];
extern char D_00721930[];

int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer)
{
    int i;
    int ret;
    int j;

    cmd_sem_init();
    if (D_0069A528 != PollSema(D_0069A528)) {
        return 0;
    }
    D_0069A51C = 1;
    if (sceCdSync(1)) {
        SignalSema(D_0069A528);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_0069A54C < 0) {
        while (1) {
            if (sceSifBindRpc(&D_00746180, 0x80000597, 0) < 0) {
                if (D_0069A510 > 0) {
                    scePrintf(D_007218D8);
                }
                j = 0x100000;
                while (j-- != 0) {
                }
                continue;
            }
            if (D_00746180.data[9] != 0) {
                D_0069A54C = 0;
                break;
            }
            j = 0x100000;
            while (j-- != 0) {
            }
        }
    }
    for (i = 0; i < 256 && (D_00746000.name[i] = name[i]) != 0; i++) {
    }
    if (i == 256) {
        D_00746000.name[255] = 0;
    }
    if (D_0069A510 > 0) {
        scePrintf(D_007218F8, D_00746000.name);
    }
    D_00746000.layer = layer;
    D_00746000.dest = &D_00746000;
    sceSifWriteBackDCache(&D_00746000, sizeof(SearchFileBuf));
    if (sceSifCallRpc(&D_00746180, 0, 0, &D_00746000, sizeof(SearchFileBuf), &D_00746140, 4, 0, 0) < 0) {
        SignalSema(D_0069A528);
        return 0;
    }
    memcpy(fp, (void *)((unsigned int)&D_00746000 | 0x20000000), sizeof(sceCdlFILE));
    if (D_0069A510 > 0) {
        scePrintf(D_00721910, fp->name);
    }
    if (D_0069A510 > 0) {
        scePrintf(D_00721920, fp->size);
    }
    if (D_0069A510 > 0) {
        scePrintf(D_00721930, fp->lsn);
    }
    ret = *(int *)((unsigned int)&D_00746140 | 0x20000000);
    SignalSema(D_0069A528);
    return ret;
}
