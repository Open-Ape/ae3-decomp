#pragma interface

extern char D_006A60A8[];
extern "C" void func_001661EC(void *);
extern "C" void func_00161F70(void *);

struct CylinderEmitter {
    virtual ~CylinderEmitter();

    unsigned char reserved_4[0x37C];
    void *field_380;
};

CylinderEmitter::~CylinderEmitter() {
    field_380 = D_006A60A8;
    func_001661EC(&field_380);
    func_00161F70(this);
}
