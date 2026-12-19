#define _POSIX_C_SOURCE 200809L
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    if (argc != 2)
    {
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0)
    {
        perror("open");
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) < 0)
    {
        perror("fstat");
        close(fd);
        return 1;
    }
    if (!S_ISREG(st.st_mode))
    {
        close(fd);
        return 1;
    }

    if (st.st_size == 0)
    {
        close(fd);
        printf("0 0\n");
        return 0;
    }

    size_t size = st.st_size;
    void *map = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED)
    {
        perror("mmap");
        close(fd);
        return 1;
    }
    close(fd);

    unsigned char *data = map;

    size_t best_len = 0;
    size_t best_line = 1;
    size_t cur_len = 0;
    size_t line_no = 1;

    for (size_t i = 0; i < size; i++)
    {
        if (data[i] == '\n')
        {
            if (cur_len > best_len)
            {
                best_len = cur_len;
                best_line = line_no;
            }
            cur_len = 0;
            line_no++;
        }
        else
        {
            cur_len++;
        }
    }

    if (cur_len > 0)
    {
        if (cur_len > best_len)
        {
            best_len = cur_len;
            best_line = line_no;
        }
    }

    munmap(map, size);
    printf("%zu %zu\n", best_line, best_len);
}
