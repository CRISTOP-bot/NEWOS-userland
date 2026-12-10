/*
 * Maintainer: Cristopher Borjas <borjascristopher88@gmail.com>
 * Source: userland/user/programs/ping/ping_main.c
 * Description: NEWOS ping — ICMP echo via SYS_NET_PING.
 * Added: 2026-11-22
 */
#include "../../lib/nshlib.h"

/* Minimal busybox-compatible options: -c COUNT and -W TIMEOUT_MS. */
static int parse_uint(const char *s, int *out)
{
    int v = 0;

    if (!s || !*s)
        return -1;
    while (*s) {
        if (*s < '0' || *s > '9')
            return -1;
        if (v > 1000000)
            return -1;
        v = v * 10 + (*s++ - '0');
    }
    *out = v;
    return 0;
}

int main(int argc, char **argv)
{
    char ipbuf[16];
    u32 ip = 0;
    u32 timeout_ms = 1000;
    long rtt;
    int count = 4;
    int i;

    for (i = 1; i < argc; i++) {
        if (nstrcmp(argv[i], "-c") == 0 && i + 1 < argc) {
            if (parse_uint(argv[++i], &count) != 0 || count < 1)
                return fail("ping", "bad count");
        } else if (nstrcmp(argv[i], "-W") == 0 && i + 1 < argc) {
            int ms;
            if (parse_uint(argv[++i], &ms) != 0 || ms < 1)
                return fail("ping", "bad timeout");
            timeout_ms = (u32)ms;
        } else if (argv[i][0] == '-') {
            return fail("ping", "usage: ping [-c COUNT] [-W MS] HOST");
        } else {
            break;
        }
    }
    if (i >= argc)
        return fail("ping", "usage: ping [-c COUNT] [-W MS] HOST");

    if (nsh_resolve(argv[i], &ip) != 0)
        return fail("ping", "cannot resolve host");
    nsh_ip_str(ip, ipbuf);

    for (int n = 0; n < count; n++) {
        rtt = sys_net_ping(ip, timeout_ms);

        if (rtt < 0)
            return fail("ping", "no reply from host");
        nputs(ipbuf);
        putf(": icmp_seq=%d time=%d ms ttl=64\n", n + 1,
             (int)(rtt / 1000), 64);
    }

    putf("PING %s: packets=%d transmitted=%d received=%d loss=%d\n", ipbuf,
         count, count, count, 0);
    return 0;
}
