typedef struct {
    int id, owner;
} Player;

unsigned char *D_0072C618;
int D_0072C61C;
void sh_assertValid(int);
Player *sh_getPointer(int);
void Sg2Slot_releaseNote(int, int, int);

void Sg2Midi_noteOff(void)
{
    sh_assertValid(D_0072C61C);
    Player *p = sh_getPointer(D_0072C61C);
    int status = D_0072C618[0];
    Sg2Slot_releaseNote(p->owner, status & 15, D_0072C618[1]);
}
