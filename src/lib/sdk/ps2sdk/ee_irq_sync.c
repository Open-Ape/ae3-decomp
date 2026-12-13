/*
# _____     ___ ____     ___ ____
#  ____|   |    ____|   |        | |____|
# |     ___|   |____ ___|    ____| |    \    PS2DEV Open Source Project.
#-----------------------------------------------------------------------
# (c) 2003 Marcus R. Brown (mrbrown@0xd6.org)
# Licenced under Academic Free License version 2.0
# Review ps2sdk README & LICENSE files for further details.
*/
#define EE_SYNC() __asm__ __volatile__("sync")

int _iEnableIntc(int channel);
int _iDisableIntc(int channel);
int _iEnableDmac(int channel);
int _iDisableDmac(int channel);

int iEnableIntc(int intc)
{
    int res = _iEnableIntc(intc);
    EE_SYNC();

    return res;
}

int iDisableIntc(int intc)
{
    int res = _iDisableIntc(intc);
    EE_SYNC();

    return res;
}

int iEnableDmac(int dmac)
{
    int res = _iEnableDmac(dmac);
    EE_SYNC();

    return res;
}

int iDisableDmac(int dmac)
{
    int res = _iDisableDmac(dmac);
    EE_SYNC();

    return res;
}
