typedef unsigned long u_long;

typedef struct {
    u_long func : 14;
    u_long type : 2;
    u_long size : 8;
    u_long count : 8;
    u_long pad : 32;
} DbcCmd;

void *memcpy(void *, const void *, unsigned int);
int sceDbcSendData2(int, DbcCmd, void *, void *);

int sceVibSetActParam(int socket_number, int profile_size, const unsigned char *profile, int data_size,
                      const unsigned char *data)
{
    DbcCmd cmd;
    struct {
        int profile_size;
        int data_size;
        unsigned char buf[0x28];
    } send;
    int rsize[4];

    send.data_size = data_size;
    rsize[0] = 0x28;
    cmd.func = 0xB;
    cmd.type = 1;
    cmd.size = 3;
    cmd.count = 1;
    memcpy(send.buf, data, data_size);
    send.profile_size = profile_size;
    memcpy(send.buf + data_size, profile, profile_size);
    return sceDbcSendData2(socket_number, cmd, rsize, &send);
}

int sceDbcReceiveData(int socket, DbcCmd command, int *size, void *profile);

int sceVibGetProfile(int socket, void *profile)
{
    DbcCmd cmd;
    int size[4];
    int status;
    cmd.func = 2;
    cmd.type = 2;
    cmd.size = 3;
    cmd.count = 1;
    status = sceDbcReceiveData(socket, cmd, size, profile);
    if (status < 0)
        return status;
    return size[0];
}
