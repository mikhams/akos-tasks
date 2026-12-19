#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <unistd.h>
#include <stdio.h>

int main(void)
{
    unsigned char buf[4096];
    int prev = 0;

    while (1)
    {
        ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
        if (n == -1)
        {
            if (errno == EINTR)
                continue;
            return 1;
        }
        if (n == 0)
        {
            break;
        }
        unsigned char out[4096];
        size_t out_len = 0;

        for (ssize_t i = 0; i < n; i++)
        {
            if (buf[i] == 0x20)
            {
                if (!prev)
                {
                    out[out_len++] = 0x20;
                    prev = 1;
                }
            }
            else
            {
                out[out_len++] = buf[i];
                prev = 0;
            }
        }

        size_t written = 0;
        while (written < out_len)
        {
            ssize_t w = write(STDOUT_FILENO, out + written, out_len - written);
            if (w < 0)
            {
                if (errno == EINTR)
                    continue;
                return 1;
            }
            written += w;
        }
    }
}
