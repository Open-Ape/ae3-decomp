void enemy_Spin_begin(void *, int, int, float, float);
/* Binds the puppet and initializes its spin with the supplied value before the motion command requests the action. */
void groundEnemy_prepareSpin(int *p, int v, float y)
{
    p[1]=v;
    enemy_Spin_begin(p,0,0,0.0f,y);
}
