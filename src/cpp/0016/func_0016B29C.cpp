#pragma interface

extern char D_006A6118[];
extern "C" void func_001661EC(void *);
extern "C" void func_00161F70(void *);

struct C_006A60E8 {
    virtual ~C_006A60E8();

    unsigned char reserved_4[0x37C];
    void *field_380;
};

C_006A60E8::~C_006A60E8() {
    field_380 = D_006A6118;
    func_001661EC(&field_380);
    func_00161F70(this);
}
