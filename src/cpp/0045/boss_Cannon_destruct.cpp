#pragma interface

extern char D_006A3280[];
extern "C" void func_0010D608(void *);
extern "C" void func_0023F9A0(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_Cannon {
    virtual ~boss_Cannon();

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

boss_Cannon::~boss_Cannon() {
    field_2F0 = D_006A3280;
    func_0010D608(&member_270);
    func_0010D608(&member_1F0);
    func_0010D608(&member_170);
    func_0023F9A0(&member_128);
    boss_bossBase_destruct_base(this);
}
