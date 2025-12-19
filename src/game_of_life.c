#include <stdio.h>
#include <ncurses.h>
#define height 25
#define weight 80
#define ALIVE '#'
#define DEAD '.'
#define PROBABILITY 25
#define HISTORY_SIZE 10
#define COLS 80
#define ROWS 25

int main(void){
    char pole[25][80];
    // create_random_grid(pole);
    // output(pole);
    test_loop_basic();
    return 0;
}

void create_random_grid(char mas[25][80]) {
    srand(time(NULL)); 
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            // 25% шанс, что клетка будет живой
            if (rand() % 100 < PROBABILITY) {
                mas[i][j] = ALIVE;
            } else {
                mas[i][j] = DEAD;
            }
        }
    }
}

void output(char mas[25][80]){
// Верхняя граница
    printf("┌");
    for (int j = 0; j < 80; j++) printf("─");
    printf("┐\n");
    
    // Поле с боковыми границами
    for (int i = 0; i < 25; i++) {
        printf("│");  // Левая граница
        for (int j = 0; j < 80; j++) {
            printf("%c", mas[i][j]);
        }
        printf("│\n");  // Правая граница + перевод строки
    }
    
    // Нижняя граница
    printf("└");
    for (int j = 0; j < 80; j++) printf("─");
    printf("┘\n");
}


int count_neighbors(char pole[25][80],int row, int col) {
    int count = 0;
    
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            // Проверяем, не является ли это центральной клеткой
            int is_center = (i == 0 && j == 0);
            
            if (!is_center) {
                int ni = (row + i + 25) % 25;
                int nj = (col + j + 80) % 80;
                
                if (pole[ni][nj] == ALIVE) {
                    count++;
                }
            }
        }
    }
    
    return count;
}

void calculate_next_generation(char pole[25][80]) {
    char next_pole[25][80];  // Временный массив для нового поколения
    
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            int neighbors = count_neighbors(pole,i, j);
            
            // Правила игры "Жизнь":
            if (pole[i][j] == ALIVE) {
                // 1. Живая клетка с 2 или 3 соседями выживает
                if (neighbors == 2 || neighbors == 3) {
                    next_pole[i][j] = ALIVE;
                } else {
                    // 2. Живая клетка с <2 или >3 соседей умирает
                    next_pole[i][j] = DEAD;
                }
            } else {
                // 3. Мертвая клетка ровно с 3 соседями оживает
                if (neighbors == 3) {
                    next_pole[i][j] = ALIVE;
                } else {
                    next_pole[i][j] = DEAD;
                }
            }
        }
    }
    
    // Копируем новое поколение в основной массив
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            pole[i][j] = next_pole[i][j];
        }
    }
}

void copy_grid(char dest[25][80], char src[25][80]) {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            dest[i][j] = src[i][j];
        }
    }
}


void test_loop_basic() {
    char grid[25][80];
    int step = 0;
    create_random_grid(grid);
    while (1) {
        printf("Шаг %d:\n", step);
        output(grid);
        
        // Просто рассчитываем следующее поколение
        calculate_next_generation(grid);
        
        // Пауза между шагами
        usleep(10000);
        step++;
    }
}