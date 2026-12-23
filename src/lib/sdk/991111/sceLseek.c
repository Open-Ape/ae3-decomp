typedef struct {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

typedef struct {
    int fd;
    int mode;
    int pad[2];
} FsIob;

typedef struct {
    int sema;
    int *result;
    int size;
    int fd;
    int offset;
    int whence;
    int iob;
} LseekArg;

extern FsIob D_0076D4C0[];
extern LseekArg D_0076BFC0;
extern int D_006A181C;
extern int D_006A182C;
extern volatile int D_006A1798[32];
extern int D_0076D6C0;
extern int D_0076CC00[];
extern char D_0072B6A0[];

FsIob *get_iob(int fd);
int _sceFsWaitS(int n);
int _sceFsSigSema(void);
int CreateSema(SemaParam *p);
int DeleteSema(int sema);
int SignalSema(int sema);
int WaitSema(int sema);
int sceFsSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *, int);

int sceLseek(int fd, int offset, int whence)
{
    LseekArg *arg = &D_0076BFC0;
    int mode;
    FsIob *iob;
    SemaParam sp;
    int result;
    int sema;
    int flags;
    int i;
    int ret;

    iob = get_iob(fd);
    _sceFsWaitS(4);
    if (D_006A181C == 0 || iob == 0 || (mode = iob->mode) == 0) {
        _sceFsSigSema();
        return -9;
    }
    arg->fd = iob->fd;
    arg->offset = offset;
    arg->whence = whence;
    arg->iob = iob - D_0076D4C0;
    sp.max_count = 1;
    sp.init_count = 0;
    sp.option = (unsigned int)D_0072B6A0;
    sema = CreateSema(&sp);
    flags = mode;
    arg->sema = sema;
    arg->result = &result;
    arg->size = 4;
    if (flags & 0x8000) {
        WaitSema(D_006A182C);
        for (i = 0; i < 32; i++) {
            if (D_006A1798[i] == -1) {
                D_006A1798[i] = arg->sema;
                arg->sema = -arg->sema;
                break;
            }
        }
        SignalSema(D_006A182C);
    }
    if (sceFsSifCallRpc(&D_0076D6C0, 4, 0, &D_0076BFC0, 0x1c, D_0076CC00, 4, 0, 0, flags & 0x8000) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -11;
    }
    ret = *(int *)((unsigned int)D_0076CC00 | 0x20000000);
    _sceFsSigSema();
    if (ret == 0) {
        DeleteSema(sema);
        return -11;
    }
    if (flags & 0x8000) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
