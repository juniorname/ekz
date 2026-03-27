#include <ncurses.h>
#include <stdio.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25

void input(int grid[HEIGHT][WIDTH]);
void display(int grid[HEIGHT][WIDTH]);
int count_neighbors(int grid[HEIGHT][WIDTH], int y, int x);
void update_grid(int grid[HEIGHT][WIDTH]);
int is_alive(int grid[HEIGHT][WIDTH]);

int main() {
    int grid[HEIGHT][WIDTH];
    int delay = 100000;
    int run = 1;
    input(grid);
    if (!freopen("/dev/tty", "r", stdin)) run = 0;
    if (run) {
        initscr();
        noecho();
        curs_set(0);
        nodelay(stdscr, TRUE);
        while (run) {
            display(grid);
            update_grid(grid);
            int ch = getch();
            if (ch == 'a' || ch == 'A') delay = (delay > 10000) ? delay - 10000 : 0;
            if (ch == 'z' || ch == 'Z') delay += 10000;
            if (ch == ' ') run = 0;
            usleep(delay);
        }
        endwin();
    }
    return 0;
}

void input(int grid[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (scanf("%d", &grid[i][j]) != 1) grid[i][j] = 0;
        }
    }
}

void display(int grid[HEIGHT][WIDTH]) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printw("%c", grid[i][j] ? '#' : '.');
        }
        printw("\n");
    }
    refresh();
}

int count_neighbors(int grid[HEIGHT][WIDTH], int y, int x) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (!(i == 0 && j == 0)) {
                int ny = (y + i + HEIGHT) % HEIGHT;
                int nx = (x + j + WIDTH) % WIDTH;
                count += grid[ny][nx];
            }
        }
    }
    return count;
}

void update_grid(int grid[HEIGHT][WIDTH]) {
    int next[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(grid, i, j);
            if (grid[i][j] && (neighbors < 2 || neighbors > 3)) {
                next[i][j] = 0;
            } else if (!grid[i][j] && neighbors == 3) {
                next[i][j] = 1;
            } else {
                next[i][j] = grid[i][j];
            }
        }
    }
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = next[i][j];
        }
    }
}

int is_alive(int grid[HEIGHT][WIDTH]) {
    int alive = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            alive += grid[i][j];
        }
    }
    return alive > 0;
}
