#include <math.h>
#include "contract.h"

float sin_integral(float a, float b, float e) {
    if (e <= 0 || a >= b) return 0;
    float res = 0;
    int n = (int)ceilf((b - a) / e);
    for (int i = 0; i < n; i++) {
        float x = a + i * e;
        float h = fminf(e, b - x);
        res += (sinf(x) + sinf(x + h)) * 0.5f * h;
    }
    return res;
}

void quick_sort(int* arr, size_t L, size_t R) {
    size_t size = R - L + 1;
    size_t pivot = (size) / 2;
    while (L < R) {
        if (arr[L] >= arr[pivot] && arr[R] <= arr[pivot]) {
            int temp = arr[L];
            arr[L] = arr[R];
            arr[R] = temp;
            R--;
            L++;
        }
        if (arr[L] < arr[pivot]) L++;
        if (arr[R] > arr[pivot]) R--;

    }
    if (L == R) return;
    quick_sort(arr, 0, pivot);
    quick_sort(arr, pivot, size - 1);
}

int *sort(int *array, size_t n) {
    quick_sort(array, 0, n - 1);
    return array;
}
