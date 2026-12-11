/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"
static int all_fit(int n, uint32_t step)
{
    cache_flush();
    for (int i = 0; i < n; ++i)
        cache_load((uint32_t)i * step);

    for (int i = 0; i < n; ++i)
        if (!cache_load((uint32_t)i * step))
            return 0;

    return 1;
}

static int find_policy(int E, uint32_t step)
{
    if (E == 1)
        return POLICY_LRU;  

    int previous = -1;

    for (int trial = 0; trial < 64; ++trial) {
        cache_flush();
        for (int i = 0; i < E; ++i)
            cache_load((uint32_t)i * step);

        cache_load(0);                  
        cache_load((uint32_t)E * step);  

        int observed;
        if (!cache_load(0))
            observed = POLICY_FIFO;      
        else if (!cache_load(step))
            observed = POLICY_LRU;       
        else
            return POLICY_RANDOM;        

        if (previous != -1 && previous != observed)
            return POLICY_RANDOM;

        previous = observed;
    }

    return previous;
}

void solve(void)
{
    int b = 0, s = 0, E = 1;

    cache_flush();
    cache_load(0);
    while (b < 7 && cache_load(1u << b))
        ++b;

    uint32_t step = 1u << (b + 9);
    while (E < 16 && all_fit(E + 1, step))
        ++E;

    while (s < 9 && all_fit(E + 1, 1u << (b + s)))
        ++s;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = find_policy(E, 1u << (b + s));
    report(b, s, E, policy, write_allocate);
}