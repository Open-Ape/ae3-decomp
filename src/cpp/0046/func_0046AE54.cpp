#pragma interface

extern "C" void func_00165220(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4940 {
    virtual ~C_006A4940();

    unsigned char reserved_4[0x128];
    unsigned char member_12C;
    unsigned char reserved_12D[0x423];
    unsigned char member_550;
};

C_006A4940::~C_006A4940() {
    func_00165220(&member_12C);
    func_0010CE28(&member_550);
    func_00103CE8(this);
}
