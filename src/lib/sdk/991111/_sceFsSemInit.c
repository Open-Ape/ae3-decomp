struct SemaParam {
    int count;
    int max_count;
    int init_count;
    int wait_threads;
    unsigned int attr;
    unsigned int option;
};

extern int D_006A1824;
extern char D_0072B658[];
extern int CreateSema(struct SemaParam *);

void _sceFsSemInit(void)
{
    struct SemaParam p;

    if (D_006A1824 == -1) {
        p.init_count = 1;
        p.max_count = 1;
        p.option = (unsigned int)D_0072B658;
        D_006A1824 = CreateSema(&p);
    }
}
