/* Empty shell that GCC start-up code uses to put a call to the constructor routine into the .init section; never
 * called itself. */
void call___do_global_ctors_aux(void)
{
    /* matching device: preserve the return address across the empty body. */
    __asm__ volatile ("" ::: "$31");
}
