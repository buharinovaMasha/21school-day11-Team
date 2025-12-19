#include <stdio.h>
#include <ncurses.h>
#define height 25
#define weight 80
#define ALIVE '#'
#define DEAD '.'
#define PROBABILITY 5
#define HISTORY_SIZE 10
#define COLS 80
#define ROWS 25

int main(void){
    char pole[25][80];
    // create_random_grid(pole);
    // output(pole);
    test_loop_basic(1000);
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

// 5. Сохраняем в историю
void save_to_history(char grid[25][80], char history[][25][80], int *history_count) {
    if (*history_count < HISTORY_SIZE) {
        copy_grid(history[*history_count], grid);
        (*history_count)++;
    } else {
        // Если история полна, сдвигаем старые записи
        for (int h = 0; h < HISTORY_SIZE - 1; h++) {
            copy_grid(history[h], history[h + 1]);
        }
        copy_grid(history[HISTORY_SIZE - 1], grid);
    }
}

bool all_dead(char grid[25][80]) {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j <80; j++) {
            if (grid[i][j] == ALIVE) {
                return false;  // Нашли живую клетку
            }
        }
    }
    return true;  // Все мертвы
}

bool is_stable(char current[25][80], char previous[25][80]) {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            if (current[i][j] != previous[i][j]) {
                return false;  // Есть изменения
            }
        }
    }
    return true;  // Абсолютно одинаковы
}

// 8. Было ли такое состояние раньше?
bool was_before(char grid[25][80], char history[][25][80], int history_count) {
    for (int h = 0; h < history_count; h++) {
        bool same = true;
        
        for (int i = 0; i < 25 && same; i++) {
            for (int j = 0; j < 80 && same; j++) {
                if (grid[i][j] != history[h][i][j]) {
                    same = false;
                }
            }
        }
        
        if (same) {
            return true;  // Нашли повторение
        }
    }
    
    return false;  // Не нашли
}

void test_loop_basic(int steps) {
    char grid[ROWS][COLS];
    char history[HISTORY_SIZE][ROWS][COLS];
    int history_count = 0;
    
    create_random_grid(grid);
    
    // Сохраняем НАЧАЛЬНОЕ состояние в историю
    copy_grid(history[history_count], grid);
    history_count++;
    
    for (int step = 0; step < steps; step++) {
        printf("Шаг %d:\n", step);
        output(grid);
        printf("\n");
        
        // 1. Все мертвы?
        bool alive_found = false;
        for (int i = 0; i < ROWS && !alive_found; i++) {
            for (int j = 0; j < COLS && !alive_found; j++) {
                if (grid[i][j] == ALIVE) alive_found = true;
            }
        }
        if (!alive_found) {
            printf("Конец: все мертвы\n");
            break;
        }
        
        // 2. Сохраняем для проверки стабильности (текущее состояние)
        char prev_grid[ROWS][COLS];
        copy_grid(prev_grid, grid);
        
        // 3. Делаем шаг вперед
        calculate_next_generation(grid);
        
        // 4. Проверяем стабильность (сравниваем новое с предыдущим)
        bool stable = true;
        for (int i = 0; i < ROWS && stable; i++) {
            for (int j = 0; j < COLS && stable; j++) {
                if (grid[i][j] != prev_grid[i][j]) stable = false;
            }
        }
        
        if (stable) {
            printf("Конец: стабильно\n");
            break;
        }
        
        // 5. Проверяем периодичность (новое состояние сравниваем с историей)
        //    Важно: проверяем ПОСЛЕ того как сделали шаг!
        bool periodic = false;
        for (int h = 0; h < history_count && !periodic; h++) {
            bool same = true;
            for (int i = 0; i < ROWS && same; i++) {
                for (int j = 0; j < COLS && same; j++) {
                    if (grid[i][j] != history[h][i][j]) same = false;
                }
            }
            if (same) periodic = true;
        }
        
        if (periodic) {
            printf("Конец: периодично\n");
            break;
        }
        
        // 6. Сохраняем НОВОЕ состояние в историю
        if (history_count < HISTORY_SIZE) {
            copy_grid(history[history_count], grid);
            history_count++;
        } else {
            // Сдвигаем историю если полна
            for (int h = 0; h < HISTORY_SIZE - 1; h++) {
                copy_grid(history[h], history[h + 1]);
            }
            copy_grid(history[HISTORY_SIZE - 1], grid);
        }
        
        usleep(500000);  // 500 мс задержка
    }
    
    if (steps >= 0) {
        printf("Достигнут лимит %d шагов\n", steps);
    }
}