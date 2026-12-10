/*
 * Maintainer: Cristopher Borjas <borjascristopher88@gmail.com>
 * Source: userland/user/programs/dns/dns_main.c
 * Description: dns — resolve a hostname to IPv4 addresses (SYS_NET_DNS).
 * Added: 2026-12-10
 */
#include "../../lib/nshlib.h"

int main(int argc, char **argv)
{
    u32 ips[8];
    char ipbuf[16];
    int n;

    if (argc != 2)
        return fail("dns", "usage: dns HOST");
    n = (int)sys_net_dns(argv[1], ips, 8);
    if (n <= 0)
        return fail("dns", "cannot resolve host");
    for (int i = 0; i < n; i++) {
        nsh_ip_str(ips[i], ipbuf);
        nputs(ipbuf);
        nputc('\n');
    }
    return 0;
}
