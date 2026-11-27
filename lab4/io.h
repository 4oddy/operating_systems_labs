#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAXN 1024

static void put(const char *s) { write(1, s, strlen(s)); }

static void put_int(int v) {
    char buf[24];
    int i = 24;
    unsigned u = v < 0 ? -(unsigned)v : v;
    do buf[--i] = '0' + u % 10; while (u /= 10);
    if (v < 0) buf[--i] = '-';
    write(1, buf + i, 24 - i);
}

static void put_float(float f) {
    double d = f;
    if (d < 0) { put("-"); d = -d; }
    d += 5e-7;
    int ip = (int)d;
    int fp = (int)((d - ip) * 1e6);
    put_int(ip);
    put(".");
    for (int m = 100000; m > 0; m /= 10) {
        char c = '0' + fp / m % 10;
        write(1, &c, 1);
    }
}

static int read_line(char *buf, int max) {
    int n = 0;
    char c;
    while (n < max - 1 && read(0, &c, 1) == 1) {
        if (c == '\n') { buf[n] = 0; return n; }
        buf[n++] = c;
    }
    buf[n] = 0;
    return n ? n : -1;
}

static void run(char *line, float (*f1)(float, float, float),
                int *(*f2)(int *, size_t)) {
    char *p = line, *q;
    int cmd = (int)strtol(p, &q, 10);
    if (q == p) return;
    p = q;
    if (cmd == 1) {
        float v[3];
        for (int i = 0; i < 3; i++) {
            v[i] = strtof(p, &q);
            p = q;
        }
        put_float(f1(v[0], v[1], v[2]));
        put("\n");
    } else if (cmd == 2) {
        int arr[MAXN];
        size_t n = 0;
        for (;;) {
            int x = (int)strtol(p, &q, 10);
            if (q == p || n == MAXN) break;
            arr[n++] = x;
            p = q;
        }
        f2(arr, n);
        for (size_t i = 0; i < n; i++) {
            put_int(arr[i]);
            put(i + 1 < n ? " " : "\n");
        }
    }
}
