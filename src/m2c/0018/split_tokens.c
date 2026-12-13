/* The US executable contains three copies of this in-place tokenizer. */
static __inline__ __attribute__((always_inline)) int split_tokens(signed char *line, signed char **tokens, int limit) {
    int count = 0;
    unsigned int first;
    while ((first = *(unsigned char *)line)) {
        signed char ch = first;
        while (ch == ' ' || ch == '\t')
            ch = *++line;
        if (!*line)
            break;
        *tokens++ = line;
        ++count;
        while (*line && *line != ' ' && *line != '\t')
            ++line;
        if (*line)
            *line++ = 0;
        if (count == limit)
            break;
    }
    return count;
}

int func_00187E30(signed char *line, signed char **tokens, int limit) {
    return split_tokens(line, tokens, limit);
}

int func_00189C04(signed char *line, signed char **tokens, int limit) {
    return split_tokens(line, tokens, limit);
}

int func_0025E198(signed char *line, signed char **tokens, int limit) {
    return split_tokens(line, tokens, limit);
}
