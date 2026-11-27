// compilate
// gcc -dynamiclib -o libimpl1.dylib impl1.c
// gcc -dynamiclib -o libimpl2.dylib impl2.c
// gcc -o prog1 prog1.c -L. -limpl1 -Wl,-rpath,.
// gcc -o prog2 prog2.c

#include "contract.h"
#include "io.h"
#include <dlfcn.h>

const char *paths[2] = {"./libimpl1.dylib", "./libimpl2.dylib"};

void *lib;
float (*f1)(float, float, float);
int *(*f2)(int *, size_t);

int load(int idx)
{
    if (lib)
        dlclose(lib);
    lib = dlopen(paths[idx], RTLD_LOCAL | RTLD_LAZY);
    if (!lib)
        return -1;
    *(void **)&f1 = dlsym(lib, "sin_integral");
    *(void **)&f2 = dlsym(lib, "sort");
    return f1 && f2 ? 0 : -1;
}

int main(void)
{
    int cur = 0;
    if (load(cur) < 0)
    {
        put("load error\n");
        return 1;
    }

    char line[8192];
    while (read_line(line, sizeof line) >= 0)
    {
        if (line[0] == '0')
        {
            cur = 1 - cur;
            if (load(cur) < 0)
            {
                put("load error\n");
                return 1;
            }
            put("switched to impl");
            put_int(cur + 1);
            put("\n");
        }
        else
        {
            run(line, f1, f2);
        }
    }
    return 0;
}
