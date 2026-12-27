typedef struct {
    void **map;
    unsigned int map_size;
    void *s_cur, *s_first, *s_last;
    void ***s_node;
    void *f_cur, *f_first, *f_last;
    void ***f_node;
} Deque;
void free(void *);
void deque_destroyNodes_FileReadTask(Deque *d, void ***a, void ***b);
void deque_destroyNodes_ConsoleLine(Deque *d, void ***a, void ***b);



/* Frees the blocks and the table of blocks of the lines of a scroll console. */
void deque_destruct_base_ConsoleLine(Deque *d) {
    if (d->map) {
        void **p;
        deque_destroyNodes_ConsoleLine(d, d->s_node, d->f_node + 1);
        p = d->map;
        if (d->map_size) free(p);
    }
}
