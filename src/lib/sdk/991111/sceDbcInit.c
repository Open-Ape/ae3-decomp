typedef struct {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

typedef struct {
    int pad[9];
    void *serve;
} sceSifClientData;

extern int D_0069E330;
extern int D_00757E00;
extern sceSifClientData D_00755940;
extern sceSifClientData D_00755990;
extern sceSifClientData D_007559B8[2];
extern int D_00757DC0[16];
extern char D_00757D40[];
extern char D_00728038[];
extern char D_00728050[];
extern char D_00728078[];
extern char D_007280A8[];
extern char D_007280B8[];

int sceSifInitRpc(unsigned int mode);
int sceSifBindRpc(sceSifClientData *cd, unsigned int request, unsigned int mode);
int sceDbcGetModVersion(void);
void scePrintf(const char *fmt, ...);
int DPRINT(const char *fmt, ...);
int CreateSema(SemaParam *p);
int sceDbcSetWorkAddr(void *addr);

int sceDbcInit(void)
{
    SemaParam sp;
    int i;
    int ver;
    int j;

    if (D_0069E330 == 1) {
        return 1;
    }
    D_00757E00 = 0;
    sceSifInitRpc(0);

    while (1) {
        if (sceSifBindRpc(&D_00755940, 0x80001300, 0) < 0) {
            { DPRINT(D_00728038); return 0; }
        }
        if (D_00755940.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i--) ;
    }

    ver = sceDbcGetModVersion();
    if ((ver >> 4) != 0x31) {
        scePrintf(D_00728050);
        scePrintf(D_00728078, 3, 0x10, ver >> 8, ver & 0xFF);
        return 0;
    }

    while (1) {
        if (sceSifBindRpc(&D_00755990, 0x8000131C, 0) < 0) {
            { DPRINT(D_00728038); return 0; }
        }
        if (D_00755990.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i--) ;
    }

    for (j = 0; j < 2; j++) {
        while (1) {
            if (sceSifBindRpc(&D_007559B8[j], 0x8000131E + j, 0) < 0) {
                { DPRINT(D_00728038); return 0; }
            }
            if (D_007559B8[j].serve != 0) {
                break;
            }
            i = 0x10000;
            while (i--) ;
        }
    }

    sp.initCount = 1;
    sp.maxCount = 0x7F;
    sp.option = (unsigned int)D_007280A8;
    D_00757E00 = CreateSema(&sp);
    if (D_00757E00 < 0) {
        return 0;
    }

    for (i = 15; i >= 0; i--) {
        D_00757DC0[i] = 0;
    }
    DPRINT(D_007280B8, D_00757D40);
    sceDbcSetWorkAddr(D_00757D40);
    D_0069E330 = 1;
    return 1;

}
