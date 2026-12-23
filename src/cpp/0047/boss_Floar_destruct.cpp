#pragma interface

extern char D_006A3280[];
extern "C" void func_0010D608(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Floar {
    virtual ~boss_Floar();

    unsigned char reserved_4[0x12C];
    unsigned char member_130;
    unsigned char reserved_131[0x7F];
    unsigned char member_1B0;
    unsigned char reserved_1B1[0x7F];
    void *field_230;
};

boss_Floar::~boss_Floar() {
    field_230 = D_006A3280;
    func_0010D608(&member_1B0);
    func_0010D608(&member_130);
    boss_bossBase_destruct_base(this);
}
