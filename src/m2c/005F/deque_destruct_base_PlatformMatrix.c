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
void deque_destroyNodes_PlatformMatrix(Deque *d, void ***a, void ***b);



/* Frees all blocks of the list of last matrices when a platform is deleted. */
void deque_destruct_base_PlatformMatrix(Deque *d) {
    if (d->map) {
        void **p;
        deque_destroyNodes_PlatformMatrix(d, d->s_node, d->f_node + 1);
        p = d->map;
        if (d->map_size) free(p);
    }
}
