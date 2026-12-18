# pxbase

a collection of core user utilities for POSIX-compatible systems.

pxbase (f.k.a. hbase) is a collection of core userland utilities written in C89, designed to conform to POSIX.1-2008 while featuring common, widespread extensions.

## programs

- `yes(1)`: output a string repeatedly
- `true(1)`: return a successful status code
- `false(1)`: return an unsuccessful status code
- `pwd(1)`: print the current working directory
- `basename(1)`: strip directory and suffix components from path
- `dirname(1)`: strip last component from path
- `echo(1)`: print a line of text
- `uname(1)`: print system information
- `cat(1)`: concatenate files
- `mkdir(1)`: create directories
- `rm(1)`: unlink files
- `sleep(1)`: pause for seconds
- `tty(1)`: print the name of the terminal connected to stdin
- `rmdir(1)`: remove empty directories
- `touch(1)`: update timestamps or create files
- `test(1)`: compare and validate values
- `ls(1)`: list directory contents
- `hostname(1)`: set/get the system's hostname
- `sync(8)`: flush cache
- `env(1)`: set environment and execute a command, or print environment
- `printenv(1)`: print out the environment
- `logname(1)`: print the user's login name
- `nohup(1)`: invoke a command immune to hangups
- `ln(1)`: create links
- `link(1)`: make a hard link
- `unlink(1)`: unlink a file
- `mktemp(1)`: create a temporary file or directory
- `head(1)`: display first lines of files
- `whoami(1)`: print user name or uid
- `mkfifo(1)`: create named pipes
- `tee(1)`: duplicate stdin
- `chroot(8)`: change root directory
- `sha256(1)`: compute and check SHA256 digests

> the `ls(1)` and `touch(1)` utilities are unfinished, which means that some features specified by the standard are not implemented

## quick start

```sh
meson setup build
meson compile -C build
meson install -C build
```

> a `busybox`-style multicall executable can be enabled via the `-Dmulticall=enabled` flag

## dependencies

build-time dependencies include

- Meson
- a Meson backend (e.g. `ninja`)
- a POSIX.1-2008-compatible `libc`
- a C compiler (e.g. `gcc`)

## building

### configuration

pxbase exposes several meson build-time options

| option             | type    | default    | description                                                   |
| ------------------ | ------- | ---------- | ------------------------------------------------------------- |
| `doc`              | feature | `enabled`  | pxbase documentation                                          |
| `static`           | boolean | `false`    | build statically linked pxbase executables                    |
| `multicall`        | feature | `disabled` | build a pxbase multicall executable                           |
| `install_symlinks` | boolean | `true`     | install symlinks to the multicall executable if it is enabled |

if `install_symlinks` is `false`, `sha256sum` and `[` are not installed either, even without multicall.

> set with, e.g.:
>
> ```sh
> meson setup build -Ddoc=disabled
> ```

## documentation

man pages are installed when documentation is enabled at build-time (`-Ddoc=enabled`).

## known limitations

- POSIX conformance is not validated for most utilities
- UTF-8/multibyte support has not been tested
- `ls(1)` and `touch(1)` are incomplete

## project status

pxbase is in active development and should currently be considered experimental. known limitations are listed above.

- [CHANGELOG.md](CHANGELOG.md) — release history
- [CONTRIBUTING.md](CONTRIBUTING.md) — how to report bugs and send patches

## license

[BSD-3-Clause](https://spdx.org/licenses/BSD-3-Clause.html), see [LICENSE](./LICENSE).
