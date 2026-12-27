/* Empty shell that GCC start-up code uses to put a call to the destructor routine into the .fini section; never called
 * itself. */
void call___do_global_dtors_aux(void) {
    /* matching device: retain the return-address save in this empty stub. */
    __asm__ volatile("" ::: "$31");
}
