#pragma interface

extern char D_006A5DE8[];
extern "C" void func_001661EC(void *);

struct C_006A5DB8 {
    virtual ~C_006A5DB8();

    unsigned char reserved_4[0x2C];
    void *field_30;
};

C_006A5DB8::~C_006A5DB8() {
    field_30 = D_006A5DE8;
    func_001661EC(&field_30);
}
