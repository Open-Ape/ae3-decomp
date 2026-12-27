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
void deque_destroyNodes_SeEntityHolder(Deque *d, void ***a, void ***b);



/* Frees all memory of the list of sound holders. */
void deque_destruct_base_SeEntityHolder(Deque *d) {
    if (d->map) {
        void **p;
        deque_destroyNodes_SeEntityHolder(d, d->s_node, d->f_node + 1);
        p = d->map;
        if (d->map_size) free(p);
    }
}
