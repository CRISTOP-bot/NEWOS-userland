/*
 * Maintainer: Cristopher Borjas <borjascristopher88@gmail.com>
 * Source: userland/user/lib/nshlib.h
 * Description: nshlib: shared userland library for NEWOS /bin programs.
 * Added: 2026-10-17
 */
/* nshlib: shared userland library for NEWOS /bin programs.
 *
 * NSH = Newos Shell Hyper: the shell and the /bin toolbox these helpers back.
 *
 * Freestanding (no libc): thin int $0x80 wrappers plus the small string
 * and output helpers every command needs. Numbers and record layouts come
 * straight from the kernel ABI so the two sides cannot drift apart.
 */

#ifndef NSHLIB_H
#define NSHLIB_H

#if defined(__has_include)
#  if __has_include(<newos/syscall_abi.h>)
#    include <newos/syscall_abi.h>
#  elif __has_include(<abi/syscall_abi.h>)
#    include <abi/syscall_abi.h>
#  else
#    include "../../abi/syscall_abi.h"
#  endif
#else
#  include "../../abi/syscall_abi.h"
#endif

typedef unsigned long  u64;
typedef unsigned int   u32;
typedef unsigned short u16;
typedef unsigned char  u8;
typedef long           s64;
typedef unsigned long  size_t;
typedef int            pid_t;

/* open() flags: Linux x86_64 values (the kernel translates them to the
 * VFS read/write/create model). */
#define O_READ   0                    /* O_RDONLY */
#define O_WRITE  1                    /* O_WRONLY */
#define O_CREATE 00000100             /* O_CREAT */

/* inode mode bits (mirror of the kernel VFS modes). */
#define MODE_DIR  0040000
#define MODE_REG  0100000
#define MODE_CHAR 0020000

/* --- syscalls ---------------------------------------------------------- */
long sys_read(int fd, void *buf, u64 len);
long sys_write(int fd, const void *buf, u64 len);
long sys_open(const char *path, int flags);
long sys_close(int fd);
long sys_mkdir(const char *path);
long sys_unlink(const char *path);
long sys_rename(const char *oldpath, const char *newpath);
long sys_stat(const char *path, struct nsh_stat *st);
long sys_readdir(const char *path, struct nsh_dirent *buf, u64 bytes);
long sys_chdir(const char *path);
long sys_getcwd(char *buf, u64 size);
long sys_spawn2(const char *path, char **argv, int argc);
long sys_waitpid(pid_t pid);
long sys_getpid(void);
long sys_sleep(u64 ms);
long sys_ps(struct nsh_proc *buf, u64 bytes);
long sys_kill(pid_t pid);
long sys_uname(struct nsh_uname *u);
long sys_gettime(struct nsh_time *t);
long sys_sysinfo(struct nsh_sysinfo *si);
/* Read-only /proc helpers; return 0 on success. */
int nsh_proc_meminfo(u64 *total_kb, u64 *free_kb);
int nsh_proc_uptime(u64 *sec, u64 *centi);
long sys_fbinfo(struct nsh_fbinfo *fi);
long sys_fbwrite(const struct nsh_fbwrite *rq);
long sys_lseek(int fd, long off, int whence);
/* Needed before large sequential writes to FAT32: the driver can only extend
 * a file's cluster chain through ftruncate, not through plain write(). */
long sys_ftruncate(int fd, u64 len);
long sys_mouse_get(struct nsh_mouse *m);
/* Foreground GUI input: grab routes PS/2 bytes to sys_kbd_read() until
 * released. sys_kbd_read() is non-blocking and returns bytes copied. */
long sys_kbd_grab(int on);
long sys_kbd_read(void *buf, u64 len);
/* Tell the kernel that a userspace framebuffer compositor owns the panel:
 * fbcon stops painting logs and the legacy mouse arrow until this process
 * releases it (or exits). */
long sys_console_gui(int on);
/* Audio (fixed 48 kHz stereo 16-bit PCM playback through HDA). */
long sys_audio_open(void);
long sys_audio_write(long handle, const void *pcm, u32 bytes);
long sys_audio_close(long handle);
long sys_pipe(int fds[2]);
long sys_spawn3(const char *path, char **argv, int argc, int fdin, int fdout);
long sys_spawn4(const char *path, char **argv, int argc, int fdin, int fdout,
                int ferr);
void sys_exit(int code);

/* --- strings ----------------------------------------------------------- */
u64   nstrlen(const char *s);
int   nstrcmp(const char *a, const char *b);
int   nstrncmp(const char *a, const char *b, u64 n);
char *nstrcpy(char *d, const char *s);
char *nstrcat(char *d, const char *s);
char *nstrchr(const char *s, char c);
void *nmemcpy(void *d, const void *s, u64 n);
void *nmemset(void *d, int c, u64 n);
int   natoi(const char *s);
u64   natou(const char *s);

/* --- output ------------------------------------------------------------ */
void nputc(char c);
void nputs(const char *s);
void nputsn(const char *s, u64 n);
void putdec(long v);
void putu(u64 v);
void puthex(u64 v);
void put2(u64 v);            /* zero-padded 2 digits (clock fields) */
/* Tiny printf: %s %d %u %x %c %%. */
void putf(const char *fmt, ...);
void fputf(int fd, const char *fmt, ...);

/* Print "prog: msg" + trailing newline to stdout. Returns code. */
int fail(const char *prog, const char *msg);

/* --- network + wireless (sys_* helpers) ---------------------------- */
long sys_net_socket(int type);
long sys_net_connect(int s, u32 ip, u32 port, u32 timeout_ms);
long sys_net_bind(int s, u32 port);
long sys_net_send(int s, const void *buf, u32 len, u32 timeout_ms);
long sys_net_recv(int s, void *buf, u32 len, u32 timeout_ms);
long sys_net_close(int s);
long sys_net_dhcp(u32 timeout_ms);
long sys_net_info(struct nsh_netinfo *ni);
long sys_net_setip(u32 ip, u32 mask, u32 gw);
long sys_net_ping(u32 ip, u32 timeout_ms);
long sys_wifi_scan(struct nsh_wifi_ap *aps, int max);
long sys_wifi_connect(const char *ssid, const char *pass, u32 timeout_ms);
long sys_wifi_status(struct nsh_wifi_status *st);
long sys_wifi_disconnect(void);
long sys_net_dns(const char *name, u32 *ips, int max);

int nsh_parse_ip(const char *s, u32 *out);
void nsh_ip_str(u32 ip, char *out);
int nsh_resolve(const char *name, u32 *ip);
int nsh_http_fetch(const char *url, int out_fd, int head_only, int show_headers, int verbose);
long nsh_http_download(const char *url, int out_fd);

#endif
