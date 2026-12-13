/* The adjacent entry at 0x0041C880 also initializes these two file-wrapper fields. */
void func_0041C870(void *wrapper)
{
    *(int *)wrapper = 0;
    ((signed char *)wrapper)[4] = 0;
}
