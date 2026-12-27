void free(void *);




/* Frees a range of blocks of the list of uncounted hits. */
void deque_destroyNodes_DamageRecord(void *d, void **first, void **last) {
    for (; first < last; first++)
        free(*first);
}
