#ifndef ROMLIST_H
#define ROMLIST_H

#include "menu.h"

int romlist_scan(const char *dir, char roms[][ROM_PATH_LEN], int count, int depth);
void romlist_sort(char roms[][ROM_PATH_LEN], int count);
int romlist_find(char roms[][ROM_PATH_LEN], int count, const char *path);

#endif // ROMLIST_H