
/*
 * Cache Lab Bonus: Reverse-engineering a mystery cache.
 *
 * Geometry detection, write allocation detection
 * and replacement policy identification.
 */

#include "solver.h"

/*
 * Test whether all n blocks can coexist in the cache.
 */
static int all_fit(int n, uint32_t stride)
{
    cache_flush();

    for (int i = 0; i < n; i++) {
        cache_load((uint32_t)i * stride);
    }

    for (int i = 0; i < n; i++) {
        if (!cache_load((uint32_t)i * stride))
            return 0;
    }

    return 1;
}

void solve(void)
{
    int b = 0;
    int s = 0;
    int E = 16;
    int policy = POLICY_LRU;
    int write_allocate;

    /* Step 1: Detect block offset bits b */
    cache_flush();
    cache_load(0);

    while (b < 31 && cache_load(1u << b))
        b++;

    /* Step 2: Detect associativity E */
    uint32_t stride = 1u << (b + 9);

    for (int n = 2; n <= 17; n++) {
        if (!all_fit(n, stride)) {
            E = n - 1;
            break;
        }
    }

    /* Step 3: Detect set index bits s */
    for (int q = 1; q <= 9; q++) {
        if (!all_fit(E + 1, 1u << (b + q))) {
            s = q;
            break;
        }
    }

    /* Step 4: Detect write allocation */
    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    /* Step 5: Detect replacement policy */
    if (E > 1) {

        int lru_possible = 1;
        int fifo_possible = 1;

        stride = 1u << (b + s);

        for (int trial = 0; trial < 64; trial++) {

            cache_flush();

            for (int i = 0; i < E; i++) {
                cache_load((uint32_t)i * stride);
            }

            cache_load(0);

            cache_load((uint32_t)E * stride);

            int victim = -1;

            for (int i = 0; i < E; i++) {
                if (!cache_load((uint32_t)i * stride)) {
                    victim = i;
                    break;
                }
            }

            if (victim != 1)
                lru_possible = 0;

            if (victim != 0)
                fifo_possible = 0;

            if (!lru_possible && !fifo_possible)
                break;
        }

        if (lru_possible)
            policy = POLICY_LRU;
        else if (fifo_possible)
            policy = POLICY_FIFO;
        else
            policy = POLICY_RANDOM;
    }

    report(b, s, E, policy, write_allocate);
}
