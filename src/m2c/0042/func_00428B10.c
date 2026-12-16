void func_00428B10(void)
{
    /* matching device: preserve the return address across the empty body. */
    __asm__ volatile ("" ::: "$31");
}
