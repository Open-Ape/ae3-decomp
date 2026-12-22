#pragma interface

extern char D_006B3618[];
extern "C" void func_003214CC(void *);
extern "C" void func_0033D0E0(void *);

struct C_006B3540 {
    virtual ~C_006B3540();

    unsigned char reserved_4[0x48];
#ifndef VERSION_SCPS_15096
    /* Embedded object with its own virtual table; the Japanese class ends before it. */
    void *field_4C;
#endif
};

C_006B3540::~C_006B3540() {
#ifndef VERSION_SCPS_15096
    field_4C = D_006B3618;
    func_003214CC(&field_4C);
#endif
    func_0033D0E0(this);
}
