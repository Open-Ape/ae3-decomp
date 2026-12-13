typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;

typedef struct {
    u_char sts, std, mfd, rcyc;
    u_short express, notify;
    u_short sqwc, tqwc;
    void *rbadr;
    u_int rbsz;
} sceDmaEnv;

extern sceDmaEnv D_00758040;

sceDmaEnv *func_00412F90(sceDmaEnv *env)
{
    *env = D_00758040;
    return env;
}
