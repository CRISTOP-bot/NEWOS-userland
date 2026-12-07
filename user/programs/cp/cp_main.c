/*
 * Maintainer: Cristopher Borjas <borjascristopher88@gmail.com>
 * Source: userland/user/programs/cp/cp_main.c
 * Description: Copy one regular file to another path.
 * Added: 2026-12-07
 */
#include "../../lib/nshlib.h"

static int copy_one(const char *src, const char *dst)
{
    char buf[4096];
    long in = sys_open(src, O_READ);
    long out;
    long n;

    if (in < 0) {
        fputf(1, "cp: cannot open '%s'\n", src);
        return 1;
    }
    sys_unlink(dst);
    out = sys_open(dst, O_WRITE | O_CREATE);
    if (out < 0) {
        sys_close((int)in);
        fputf(1, "cp: cannot create '%s'\n", dst);
        return 1;
    }
    while ((n = sys_read((int)in, buf, sizeof(buf))) > 0) {
        long off = 0;
        while (off < n) {
            long w = sys_write((int)out, buf + off, (size_t)(n - off));
            if (w <= 0) {
                sys_close((int)in);
                sys_close((int)out);
                fputf(1, "cp: write error '%s'\n", dst);
                return 1;
            }
            off += w;
        }
    }
    sys_close((int)in);
    sys_close((int)out);
    if (n < 0) {
        fputf(1, "cp: read error '%s'\n", src);
        return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 3)
        return fail("cp", "usage: cp SRC DST");
    return copy_one(argv[1], argv[2]);
}
