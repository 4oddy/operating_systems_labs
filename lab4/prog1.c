#include "contract.h"
#include "io.h"

int main(void) {
    char line[8192];
    while (read_line(line, sizeof line) >= 0)
        run(line, sin_integral, sort);
    return 0;
}
