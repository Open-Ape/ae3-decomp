#pragma interface

extern char D_006A3280[];
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_ShildSp {
    virtual ~boss_ShildSp();

    unsigned char reserved_4[0x12C];
    unsigned char member_130;
    unsigned char reserved_131[0xDF];
    void *field_210;
};

boss_ShildSp::~boss_ShildSp() {
    field_210 = D_006A3280;
    func_0010CE28(&member_130);
    boss_bossBase_destruct_base(this);
}
