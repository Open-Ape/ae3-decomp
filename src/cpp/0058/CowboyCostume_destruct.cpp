#pragma interface

extern char LockList_vtable[];
extern "C" void AimList_destruct_base(void *);
extern "C" void CowboyModels_destruct(void *);
extern "C" void Costume_destruct_base(void *);

struct CowboyCostume {
    virtual ~CowboyCostume();

    unsigned char reserved_4[0x2C];
    unsigned char member_30;
    unsigned char reserved_31[0x17];
    void *field_48;
};

CowboyCostume::~CowboyCostume() {
    field_48 = LockList_vtable;
    AimList_destruct_base(&field_48);
    CowboyModels_destruct(&member_30);
    Costume_destruct_base(this);
}
