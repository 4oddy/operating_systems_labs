#include <math.h>
#include "contract.h"

float sin_integral(float a, float b, float e) {
    if (e <= 0 || a >= b) return 0;
    float res = 0;
    int n = (int)ceilf((b - a) / e);
    for (int i = 0; i < n; i++) {
        float x = a + i * e;
        float h = fminf(e, b - x);
        res += sinf(x) * h;
    }
    return res;
}

int *sort(int *array, size_t n) {
    for (size_t i = 0; i + 1 < n; i++) {
        for (size_t j = 0; j + 1 < n - i; j++) {
            if (array[j] > array[j + 1]) {
                int t = array[j];
                array[j] = array[j + 1];
                array[j + 1] = t;
            }
        }
    }
    return array;
}
