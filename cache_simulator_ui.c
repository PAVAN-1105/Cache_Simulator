#include <stdio.h>

#define MAX_CACHE_LINES 100

typedef struct
{
    int valid;
    int tag;
} CacheLine;

CacheLine cache[MAX_CACHE_LINES];

/* Initialize cache */
void initialize_cache(int lines)
{
    for (int i = 0; i < lines; i++)
    {
        cache[i].valid = 0;
        cache[i].tag = -1;
    }
}

/* Print access table header */
void print_access_table_header()
{
    printf("\n+------+-----------+-----------+\n");
    printf("| Step | Address   | Result    |\n");
    printf("+------+-----------+-----------+\n");
}

/* Print access table row */
void print_access_row(int step, int address, char *result)
{
    printf("| %-4d | %-9d | %-9s |\n", step, address, result);
}

/* Print table footer */
void print_table_footer()
{
    printf("+------+-----------+-----------+\n");
}

int main()
{
    int cache_lines, accesses;
    int address;
    int hits = 0, misses = 0;

    printf("===== CACHE SIMULATOR (UI VERSION) =====\n");

    printf("Enter number of cache lines: ");
    scanf("%d", &cache_lines);

    printf("Enter number of memory accesses: ");
    scanf("%d", &accesses);

    initialize_cache(cache_lines);

    print_access_table_header();

    for (int i = 0; i < accesses; i++)
    {
        scanf("%d", &address);

        int index = address % cache_lines;
        int tag = address / cache_lines;

        if (cache[index].valid && cache[index].tag == tag)
        {
            hits++;
            print_access_row(i + 1, address, "HIT");
        }
        else
        {
            misses++;
            cache[index].valid = 1;
            cache[index].tag = tag;
            print_access_row(i + 1, address, "MISS");
        }
    }

    print_table_footer();

    /* Print final cache state */
    printf("\n===== FINAL CACHE STATE =====\n");
    printf("+------------+------------------+\n");
    printf("| Cache Line | Stored Address   |\n");
    printf("+------------+------------------+\n");

    for (int i = 0; i < cache_lines; i++)
    {
        if (cache[i].valid)
            printf("| %-10d | %-16d |\n", i, cache[i].tag * cache_lines + i);
        else
            printf("| %-10d | EMPTY            |\n", i);
    }

    printf("+------------+------------------+\n");

    /* Performance summary */
    printf("\n===== PERFORMANCE SUMMARY =====\n");
    printf("+------------------+-------+\n");
    printf("| Metric           | Value |\n");
    printf("+------------------+-------+\n");
    printf("| Total Accesses   | %-5d |\n", accesses);
    printf("| Cache Hits       | %-5d |\n", hits);
    printf("| Cache Misses     | %-5d |\n", misses);
    printf("| Hit Ratio        | %-5.2f |\n", (float)hits / accesses);
    printf("| Miss Ratio       | %-5.2f |\n", (float)misses / accesses);
    printf("+------------------+-------+\n");

    return 0;
}
