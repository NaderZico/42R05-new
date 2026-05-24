#ifndef BSQ_H
#define BSQ_H

#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int cols;
    int rows;
    char obs;
    char empty;
    char full;
} t_map;

#endif
