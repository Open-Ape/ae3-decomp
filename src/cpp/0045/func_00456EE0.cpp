#pragma interface

extern char D_006A3280[];
extern "C" void func_0010D608(void *);
extern "C" void func_0023F9A0(void *);
extern "C" void func_00103CE8(void *);

struct C_006A3F18 {
    virtual ~C_006A3F18();

    unsigned char reserved_4[0x124];
    unsigned char member_128;
    unsigned char reserved_129[0x47];
    unsigned char member_170;
    unsigned char reserved_171[0x7F];
    unsigned char member_1F0;
    unsigned char reserved_1F1[0x7F];
    unsigned char member_270;
    unsigned char reserved_271[0x7F];
    void *field_2F0;
};

C_006A3F18::~C_006A3F18() {
    field_2F0 = D_006A3280;
    func_0010D608(&member_270);
    func_0010D608(&member_1F0);
    func_0010D608(&member_170);
    func_0023F9A0(&member_128);
    func_00103CE8(this);
}
