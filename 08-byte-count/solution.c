#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stdint.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    if (argc < 2)
    {
        return 1;
    }

    int pfd[2];
    if (pipe(pfd) == -1)
    {
        return 1;
    }

    pid_t pid = fork();
    if (pid == -1)
    {
        close(pfd[0]);
        close(pfd[1]);
        return 1;
    }

    if (pid == 0)
    {
        close(pfd[0]);
        if (dup2(pfd[1], STDOUT_FILENO) == -1)
        {
            _exit(127);
        }
        close(pfd[1]);
        execvp(argv[1], &argv[1]);
        _exit(127);
    }

    close(pfd[1]);

    uint64_t total = 0;
    unsigned char buf[65536];
    while (1)
    {
        ssize_t n = read(pfd[0], buf, sizeof(buf));
        if (n == -1)
        {
            if (errno == EINTR)
                continue;
            close(pfd[0]);
            int st;
            while (waitpid(pid, &st, 0) == -1 && errno == EINTR)
            {
            }
            return 1;
        }
        if (n == 0)
        {
            break;
        }
        total += n;
    }
    close(pfd[0]);

    int st = 0;
    pid_t w;
    do
    {
        w = waitpid(pid, &st, 0);
    } while (w == -1 && errno == EINTR);
    if (w == -1)
    {
        return 1;
    }

    int status;
    if (WIFEXITED(st))
    {
        status = WEXITSTATUS(st);
    }
    else if (WIFSIGNALED(st))
    {
        status = 128 + WTERMSIG(st);
    }
    else
    {
        status = 1;
    }

    if (printf("%llu %d\n", (unsigned long long)total, status) < 0)
    {
        return 1;
    }
    if (fflush(stdout) != 0)
    {
        return 1;
    }
    return 0;
}
