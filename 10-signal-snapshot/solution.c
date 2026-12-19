#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <sys/signalfd.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

int main(void)
{
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGUSR1);
    sigaddset(&mask, SIGTERM);

    if (sigprocmask(SIG_BLOCK, &mask, NULL) == -1)
    {
        return 1;
    }
    int sfd = signalfd(-1, &mask, 0);
    if (sfd == -1)
    {
        return 1;
    }
    printf("%d\n", getpid());
    fflush(stdout);

    int count = 0;
    struct signalfd_siginfo si;

    while (1)
    {
        ssize_t n = read(sfd, &si, sizeof(si));
        if (n == -1 && errno == EINTR)
        {
            continue;
        }
        if (n != sizeof(si))
        {
            return 1;
        }
        if (si.ssi_signo == SIGUSR1)
        {
            count++;
            printf("%d\n", count);
            fflush(stdout);
        }
        else if (si.ssi_signo == SIGTERM)
        {
            close(sfd);
            return 0;
        }
    }
}
