#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/types.h>

#define BUFFER_SIZE 1

int is_txt_file(const char *filename) {
    const char *ext = ".txt";
    size_t len = strlen(filename);
    size_t ext_len = strlen(ext);

    if (len < ext_len) return 0;
    return strcmp(filename + len - ext_len, ext) == 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_directory> <output_file>\n", argv[0]);
        return 1;
    }

    const char *source_dir = argv[1];
    const char *output_file = argv[2];

    DIR *dir = opendir(source_dir);
    if (dir == NULL) {
        perror("opendir");
        return 1;
    }

    int out_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd < 0) {
        perror("open output_file");
        closedir(dir);
        return 1;
    }

    struct dirent *entry;
    char filepath[4096];

    while ((entry = readdir(dir)) != NULL) {

        if (entry->d_name[0] == '.') continue;

        if (!is_txt_file(entry->d_name)) continue;

        snprintf(filepath, sizeof(filepath), "%s/%s", source_dir, entry->d_name);

        int in_fd = open(filepath, O_RDONLY);
        if (in_fd < 0) {
            perror("open input file");
            continue;
        }

        char buf[BUFFER_SIZE];
        ssize_t nread;

        while ((nread = read(in_fd, buf, BUFFER_SIZE)) > 0) {
            if (buf[0] != ' ') {
                ssize_t nwritten = write(out_fd, buf, nread);
                if (nwritten < 0) {
                    perror("write");
                    close(in_fd);
                    close(out_fd);
                    closedir(dir);
                    return 1;
                }
            }
        }

        if (nread < 0) {
            perror("read");
            close(in_fd);
            close(out_fd);
            closedir(dir);
            return 1;
        }

        close(in_fd);
    }

    closedir(dir);
    close(out_fd);

    return 0;
}
