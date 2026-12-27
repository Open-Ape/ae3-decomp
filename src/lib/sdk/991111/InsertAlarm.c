typedef unsigned long u64;
typedef unsigned long long u64_t;

typedef struct Alarm {
    struct Alarm *next;
    struct Alarm *prev;
    int pad08;
    int pad0C;
    unsigned long long f10;
    unsigned long long f18;
    unsigned long long f20;
} Alarm;

typedef struct {
    int pad[6];
    Alarm *head;
} AlarmCtl;

extern AlarmCtl g_Timer;

void InsertAlarm(Alarm *a)
{
    unsigned long long t = a->f20 + a->f10 - a->f18;
    Alarm *prev = 0;
    Alarm *cur = g_Timer.head;

    while (cur != 0) {
        if (t < cur->f20 + cur->f10 - cur->f18)
            break;
        prev = cur;
        cur = cur->next;
    }
    a->prev = prev;
    a->next = cur;
    if (cur != 0)
        cur->prev = a;
    if (prev != 0)
        prev->next = a;
    else
        g_Timer.head = a;
}
