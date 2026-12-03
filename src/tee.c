#include <errno.h>
#include <fcntl.h>
#include <pxbase/common.h>
#include <pxbase/tee.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int write_all(int fd, const char *buf, size_t len)
{
    ssize_t w;

    while (len > 0) {
        w = write(fd, buf, len);

        if (w < 0) {
            if (errno == EINTR)
                continue;

            return -1;
        }

        buf += (size_t)w;
        len -= (size_t)w;
    }
    return 0;
}
int pxbase_tee(int argc, char **argv)
{
    char *buf;
    const char *name;
    int append;
    int opt;
    int ret;
    int *fds;
    int flags;
    int i;
    mode_t mode;
    size_t nfds;
    size_t si;
    ssize_t r;

    append = 0;
    ret = EXIT_SUCCESS;

    while ((opt = getopt(argc, argv, "ai")) != -1) {
        switch (opt) {
        case 'a':
            append = 1;
            break;
        case 'i':
            if (signal(SIGINT, SIG_IGN) == SIG_ERR) {
                fprintf(stderr, "tee: signal: %s\n", strerror(errno));
                return EXIT_FAILURE;
            }

            break;
        case '?':
            pxbase_usage_exit(PXBASE_TEE_USAGE_STRING);
        }
    }

    argv += optind;
    argc -= optind;

    nfds = (size_t)argc + 1;
    fds = calloc(nfds, sizeof(*fds));
    buf = malloc(BUFSIZ);

    if (!fds || !buf) {
        fprintf(stderr, "tee: %s\n", strerror(ENOMEM));
        free(fds);
        free(buf);
        return EXIT_FAILURE;
    }

    flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
    mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;

    for (i = 0; i < argc; i++) {
        fds[i] = open(argv[i], flags, mode);
        if (fds[i] < 0) {
            fprintf(stderr, "tee: %s: %s\n", argv[i], strerror(errno));
            ret = EXIT_FAILURE;
        }
    }

    fds[argc] = STDOUT_FILENO;

    for (;;) {
        r = read(STDIN_FILENO, buf, BUFSIZ);
        if (r < 0) {
            if (errno == EINTR)
                continue;

            fprintf(stderr, "tee: read: %s\n", strerror(errno));
            ret = EXIT_FAILURE;
            break;
        }

        if (r == 0)
            break;

        for (si = 0; si < nfds; si++) {
            if (fds[si] >= 0 && write_all(fds[si], buf, (size_t)r) < 0) {
                name = ((int)si < argc) ? argv[si] : "stdout";
                fprintf(stderr, "tee: %s: %s\n", name, strerror(errno));
                fds[si] = -1;
                ret = EXIT_FAILURE;
            }
        }
    }

    for (i = 0; i < argc; i++)
        if (fds[i] >= 0)
            close(fds[i]);

    free(fds);
    free(buf);
    return ret;
}

#ifndef PXBASE_MULTICALL

int main(int argc, char **argv) { return pxbase_tee(argc, argv); }

#endif
