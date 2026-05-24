#include "bsq.h"

int get_min(int a, int b, int c) {
    int m = a;
    if(b < m) m = b;
    if(c < m) m = c;
    return m;
}

void solve(FILE *stream) {
    t_map map;
    if(fscanf(stream, "%d %c %c %c\n", &map.rows, &map.empty, &map.obs, &map.full) != 4) {
        fprintf(stderr, "map error\n");
        return;
    }
    if (map.empty == map.obs || map.empty == map.full || map.obs == map.full) {
        fprintf(stderr, "map error\n");
        return;
    }
    
    int max = 0;
    map.cols = -1;
    int best_r = 0;
    int best_c = 0;
    size_t buf_size = 0;

    char **grid = malloc(sizeof(char*) * map.rows);
    int **dp = malloc(sizeof(int*) * map.rows);

    for(int r = 0; r < map.rows; r++) {
        char *line = NULL;
        int len = getline(&line, &buf_size, stream);
        if(len <= 0) {
            free(line);
            goto err;
        }
        if(line[len - 1] == '\n') {
            line[len - 1] = '\0';
            len--;
        }
        if(map.cols == -1) map.cols = len;

        if(map.cols != len || len == 0) {
            free(line);
            goto err;
        }

        grid[r] = line;
        dp[r] = malloc(sizeof(int) * map.cols);
        
        for(int c = 0; c < map.cols; c++) {
            // Uncomment the line below only if the subject does NOT allow whitespaces
            // if(isspace((unsigned char)grid[r][c])) { free(line); goto err; }
            if(grid[r][c] == map.obs) {
                dp[r][c] = 0;
            } else if (grid[r][c] == map.empty) {
                if (r == 0 || c == 0) {
                    dp[r][c] = 1;
                } else {
                    int top_cell = dp[r - 1][c];
                    int left_cell = dp[r][c - 1];
                    int diag_cell = dp[r - 1][c - 1];

                    dp[r][c] = 1 + get_min(top_cell, left_cell, diag_cell);
                }

                if(dp[r][c] > max) {
                    max = dp[r][c];
                    best_c = c;
                    best_r = r;
                }
            } else {
                goto err;
            }
        }
    }
    
    if(max > 0) {
        int start_r = best_r - max + 1;
        int start_c = best_c - max + 1;
        for(int r = start_r; r <= best_r; r++) {
            for(int c = start_c; c <= best_c; c++) {
                grid[r][c] = map.full;
            }
        }
    }

    for(int r = 0; r < map.rows; r++) {
        fputs(grid[r], stdout);
        putchar('\n');
        free(grid[r]);
        free(dp[r]);
    }
    free(grid);
    free(dp);
    return;
    err:
        fprintf(stderr, "map error\n");
}

int main (int argc, char **argv) {
    if(argc == 1) solve(stdin);

    for(int i = 1; i < argc; i++) {
        FILE *stream = fopen(argv[i], "r");
        if(stream) {
            solve(stream);
            fclose(stream);
        } else {
            fprintf(stderr, "map error\n");
            return 0;
        }

        if(i < argc - 1) printf("\n");
    }
    return 0;
}
