typedef unsigned long u_long;
typedef struct Alarm {
    struct Alarm *next;
    volatile int id;
    void *handler;
    void *common;
} Alarm;

extern Alarm *D_00771280;
int DIntr(void);
int EIntr(void);
int AllocTimerCounter(void);
int SetTimerHandler(int id, u_long clock, void *cb, void *arg);
int StartTimerCounter(int id);
u_long AlarmHandler(int id, u_long a, u_long b, void *arg, void *addr);

static inline Alarm *AllocAlarm(void)
{
    Alarm *p = D_00771280;
    if (p != 0)
        D_00771280 = p->next;
    return p;
}

static inline void FreeAlarm(Alarm *p)
{
    p->next = D_00771280;
    D_00771280 = p;
    p->id = 0;
}

int SetTimerAlarm(u_long clock, void *handler, void *common)
{
    int stat;
    Alarm *p;
    int id;

    if (handler == 0)
        return 0x80000016;
    stat = DIntr();
    p = AllocAlarm();
    if (p == 0) {
        if (stat)
            EIntr();
        return 0x80008005;
    }
    id = AllocTimerCounter();
    if (id < 0) {
        FreeAlarm(p);
        if (stat)
            EIntr();
        return id;
    }
    p->handler = handler;
    p->common = common;
    p->id = id;
    SetTimerHandler(id, clock, AlarmHandler, p);
    StartTimerCounter(id);
    if (stat)
        EIntr();
    return ((int)p << 4) | (id & 0xFE) | 1;
}
