#include "../includes/romlist.h"
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <stdbool.h>
#include <sys/stat.h>

static bool is_rom_file(const char *filename)
{
    const char *ext = strrchr(filename, '.');

    return ext != NULL && (strcasecmp(ext, ".ch8") == 0);
}

static int compare_paths(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

int romlist_find(char roms[][ROM_PATH_LEN], int count, const char *path)
{
    for (int i = 0; i < count; i++)
    {
        if (strcmp(roms[i], path) == 0)
            return i;
    }
    return -1;
}

int romlist_scan(const char *dir, char roms[][ROM_PATH_LEN], int count, int depth)
{
    DIR *d = opendir(dir);
    if (d == NULL)
        return count;

    struct dirent *entry;
    while (count < MAX_ROMS && (entry = readdir(d)) != NULL)
    {

        const char *name = entry->d_name;

        if (name[0] == '.')
            continue;

        // Full path : dir/name
        char path[ROM_PATH_LEN];
        int path_len = snprintf(path, sizeof(path), "%s/%s", dir, name);

        if (path_len < 0 || path_len >= (int)sizeof(path))
        {
            fprintf(stderr, "Path too long: %s/%s\n", dir, name);
            continue;
        }

        // File or directory?
        struct stat st;
        if (stat(path, &st) != 0)
            continue;

        if (S_ISDIR(st.st_mode))
        {
            // Subdirectory, recurse if depth allows
            if (depth > 0)
                count = romlist_scan(path, roms, count, depth - 1);
        }
        else if (S_ISREG(st.st_mode) && is_rom_file(name))
        {
            // Regular file and a ROM file, add to list
            if (romlist_find(roms, count, path) < 0)
            {
                snprintf(roms[count], ROM_PATH_LEN, "%s", path);
                count++;
            }
        }
    }
    closedir(d);
    return count;
}

void romlist_sort(char roms[][ROM_PATH_LEN], int count)
{
    qsort(roms, count, ROM_PATH_LEN, compare_paths);
}