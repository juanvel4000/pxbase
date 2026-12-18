#include <errno.h>
#include <pxbase/chroot.h>
#include <pxbase/common.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int pxbase_chroot(int argc, char **argv)
{
    char *shell[] = {"/bin/sh", "-i", NULL};
    char *env_shell;
    char *cmd;
    int serrno;

    if (argc != 2)
        pxbase_usage_exit(PXBASE_CHROOT_USAGE_STRING);

    if ((env_shell = getenv("SHELL")) != NULL && *env_shell != '\0')
        shell[0] = env_shell;

    if (chroot(argv[1]) < 0) {
        fprintf(stderr, "chroot: %s: %s\n", argv[1], strerror(errno));
        return EXIT_FAILURE;
    }

    if (chdir("/") < 0) {
        fprintf(stderr, "chroot: /: %s\n", strerror(errno));
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        cmd = shell[0];
        execvp(cmd, shell);
    } else {
        cmd = argv[1];
        execvp(cmd, argv + 2);
    }

    serrno = errno;
    fprintf(stderr, "chroot: %s: %s\n", cmd, strerror(serrno));

    _exit(126 + (serrno == ENOENT));
}

#ifndef PXBASE_MULTICALL

int main(int argc, char **argv) { return pxbase_chroot(argc, argv); }

#endif
