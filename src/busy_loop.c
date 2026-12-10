/**
 * Lab 10 scenario 3: busy loop for 100% CPU utilization (bare metal).
 */

#pragma GCC optimize ("O0")  // keep the compiler from removing the loop

#include "pico/stdlib.h"

int main(void) {
    while (true) {
        uint32_t k;
        for (int i = 0; i < 30; i++) {
            uint32_t j = 0;
            j = ((~j >> i) + 1) * 27644437;
            k = j;
        }
        (void)k;
    }
}
