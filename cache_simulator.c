#include <stdio.h>
#include <stdlib.h>

#define MAX_CACHE_LINES 100

/* Structure for each cache line */
typedef struct
{
    int valid;
    int tag;
    int last_used; // for LRU
} CacheLine;

CacheLine cache[MAX_CACHE_LINES];
int time_counter = 0;

/* Initialize cache */
void initialize_cache(int cache_lines)
{
    for (int i = 0; i < cache_lines; i++)
    {
        cache[i].valid = 0;
        cache[i].tag = -1;
        cache[i].last_used = 0;
    }
}

/* Simulate cache access */
int access_cache(int address, int cache_lines)
{
    int index = address % cache_lines; // Direct mapping
    int tag = address / cache_lines;

    time_counter++;

    // Cache hit
    if (cache[index].valid && cache[index].tag == tag)
    {
        cache[index].last_used = time_counter;
        return 1; // HIT
    }

    // Cache miss → Replace using LRU
    cache[index].valid = 1;
    cache[index].tag = tag;
    cache[index].last_used = time_counter;

    return 0; // MISS
}

int main()
{
    int cache_lines;
    int n;
    int address;
    int hits = 0, misses = 0;

    printf("===== CACHE SIMULATOR (Direct Mapping + LRU) =====\n");

    printf("Enter number of cache lines: ");
    scanf("%d", &cache_lines);

    if (cache_lines > MAX_CACHE_LINES)
    {
        printf("Cache size exceeds limit!\n");
        return 1;
    }

    initialize_cache(cache_lines);

    printf("Enter number of memory accesses: ");
    scanf("%d", &n);

    printf("\nEnter memory addresses:\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &address);

        if (access_cache(address, cache_lines))
        {
            printf("Address %d → Cache HIT\n", address);
            hits++;
        }
        else
        {
            printf("Address %d → Cache MISS\n", address);
            misses++;
        }
    }

    printf("\n===== PERFORMANCE RESULTS =====\n");
    printf("Total Accesses : %d\n", n);
    printf("Cache Hits     : %d\n", hits);
    printf("Cache Misses   : %d\n", misses);
    printf("Hit Ratio      : %.2f\n", (float)hits / n);
    printf("Miss Ratio     : %.2f\n", (float)misses / n);

    return 0;
}
