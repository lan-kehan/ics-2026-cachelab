/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    // write_allocate, 
    int wa = 0;
    cache_flush();
    cache_store(0); 
    // write 0, 0 will miss, then write 0 again, if hit, wa, else not.
    wa = cache_store(0);

    // search for e, constuct accesses within same set, then access twice of the sequence 
    // if k > e, will miss in the second time, thus we can find e
    int e = 1;
    int set_shift = 10 + b;
    for (int k = 17; k >= 1; --k) {
        cache_flush();
        int flag = 1;
        for (uint64_t t = 0; t < k; ++t) {
            cache_load(t << set_shift);
        }
        for (uint64_t t = 0; t < k; ++t) {
            if (!cache_load(t << set_shift)) {
                flag = 0; 
                break;
            }
        }
        if (flag) {
            e = k;
            break;
        }
    }

    // search for s, if k >= s, then we access e + 1 addrs twice, second time would fail
    // if k < s, e + 1 will sucess;
    int s = 0;
    for (int k = 9; k >= 0; --k) {
        int flag = 1;
        cache_flush();
        set_shift = k + b;
        for (uint64_t j = 0; j < e + 1; ++j) {
            cache_load(j << set_shift);
        }
        for (uint64_t j = 0; j < e + 1; ++j) {
            if (!cache_load(j << set_shift)) {
                flag = 0;
                break;
            }
        }
        if (flag) {
            s = k + 1;
            break;
        }
    }

    // policy 
    // assume e = 4, then A -> B -> C -> D -> A -> E -> A or B
    int policy = POLICY_LRU;
    cache_flush();
    if (e >= 2) {
        for (int t = 0; t < 100; ++t) {
            cache_flush();
            for (int i = 0; i < e; ++i) {
                cache_load((uint64_t)i << (s + b));
            }
            cache_load((uint64_t)0);
            cache_load(((uint64_t)e) << (s + b));
            int hit_A = cache_load((uint64_t)0);

            cache_flush();
            for (int i = 0; i < e; ++i) {
                cache_load((uint64_t)i << (s + b));
            }
            cache_load((uint64_t)0);
            cache_load(((uint64_t)e) << (s + b));
            int hit_B = cache_load((uint64_t)1 << (s + b));

            if (!hit_A && hit_B) {
                // random or fifo, not lru
                policy = POLICY_FIFO;
            }
            else if (hit_A && !hit_B) {
                // lru or random, not fifo
                policy = POLICY_LRU;
            }
            else {
                policy = POLICY_RANDOM;
                break;
            }
        }
    }

    /* TODO: Find s, E, policy and write_allocate, then report them here. */
    // b, s, e, policy, write_allocate
    report(b, s, e, policy, wa);
}
