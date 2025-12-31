// sort_sizes_asc.c
#define _FILE_OFFSET_BITS 64
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct {
    const char *name;
    off_t size;  // -1 if stat() failed
} Item;

static int cmp_asc_size_then_name(const void *a, const void *b) {
    const Item *x = a, *y = b;
    int xbad = (x->size < 0), ybad = (y->size < 0);
    if (xbad != ybad) return xbad - ybad;          // valid files first
    if (x->size != y->size) return (x->size > y->size) ? 1 : -1; // ascending by size
    return strcmp(x->name, y->name);               // tie-break by name
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "Usage: %s <files...>\n", argv[0]); return 1; }

    int n = argc - 1;
    Item *v = malloc((size_t)n * sizeof *v);
    if (!v) return 1;

    for (int i = 0; i < n; i++) {
        struct stat st;
        v[i].name = argv[i + 1];
        v[i].size = (stat(v[i].name, &st) == 0) ? st.st_size : -1;
    }

    qsort(v, (size_t)n, sizeof *v, cmp_asc_size_then_name);

    for (int i = 0; i < n; i++) {
        if (v[i].size >= 0) printf("%lld\t%s\n", (long long)v[i].size, v[i].name);
        else                printf("?\t%s\n", v[i].name);
    }
    free(v);
    return 0;
}
