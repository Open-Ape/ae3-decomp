extern int D_0069E608;
extern int D_0069E60C;
extern int D_0069E610;
extern int D_00759640;

int SignalSema(int sema);
int WaitSema(int sema);
int PollSema(int sema);

int sceMcSync(int mode, int *cmd, int *result)
{
    int busy;

    if (D_0069E608 == 0)
        return -1;

    busy = 0;
    if (PollSema(D_0069E610) < 0)
        busy = 1;
    if (mode == 0 && busy) {
        WaitSema(D_0069E610);
        busy = 0;
    }
    busy = !busy;
    if (cmd != 0)
        *cmd = D_0069E608;
    if (busy) {
        D_0069E608 = 0;
        if (result != 0)
            *result = D_00759640;
        SignalSema(D_0069E60C);
    }
    return busy;
}
