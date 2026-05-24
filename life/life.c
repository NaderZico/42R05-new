#include "life.h"

int main(int argc, char **argv) {
    if(argc != 4) return 1;
    
    int w = atoi(argv[1]);
    int h = atoi(argv[2]);
    int iters = atoi(argv[3]);
    if (w <= 0 || h <= 0 || iters < 0) return 1;

    int **grid = malloc(sizeof(int*) * h);
    int **next = malloc(sizeof(int*) * h);

    for(int r = 0; r < h; r++) {
        grid[r] = calloc(w, sizeof(int));
        next[r] = calloc(w, sizeof(int));
    }

    int pr = 0, pc = 0, pen = 0;
    char cmd;

    while(read(0, &cmd, 1) > 0) {
        if(cmd == 'w') pr--;
        else if(cmd == 's') pr++;
        else if(cmd == 'a') pc--;
        else if(cmd == 'd') pc++;
        else if(cmd == 'x') pen = !pen;
        
        if(pen && pr >= 0 && pr < h && pc >= 0 && pc < w) {
            grid[pr][pc] = 1;
        }
    }

    for(int i = 0; i < iters; i++) {
        for(int r = 0; r < h; r++) {
            for(int c = 0; c < w; c++) {
                int neighbors = 0;
                for(int dr = -1; dr <= 1; dr++) {
                    for(int dc = -1; dc <= 1; dc++) {
                        if(dc == 0 && dr == 0) continue;

                        int nc = c + dc;
                        int nr = r + dr;

                        if(nr >= 0 && nr < h && nc >= 0 && nc < w && grid[nr][nc] == 1) {
                            neighbors++;
                        }
                    }
                }
                if(grid[r][c] == 1) {
                    next[r][c] = (neighbors == 2 || neighbors == 3) ? 1 : 0; 
                } else {
                    next[r][c] = (neighbors == 3) ? 1 : 0;
                }
            }
        }
        for(int r = 0; r < h; r++) {
            for(int c = 0; c < w; c++) {
                grid[r][c] = next[r][c];
            }
        }
    }

    for(int r = 0; r < h; r++) {
        for(int c = 0; c < w; c++) {
            if(grid[r][c] == 1) {
                putchar('O');
            } else {
                putchar(' ');
            }
        }
        putchar('\n');
        free(grid[r]);
        free(next[r]);
    }

    free(grid);
    free(next);
    return 0;
}
