typedef struct {
    int id, owner;
} Player;

unsigned char *D_0072C618;
int D_0072C61C;
void func_004037C0(int);
Player *func_00403410(int);
void func_003FF530(int, int, int);

void func_003F9C50(void)
{
    func_004037C0(D_0072C61C);
    Player *p = func_00403410(D_0072C61C);
    int status = D_0072C618[0];
    func_003FF530(p->owner, status & 15, D_0072C618[1]);
}
