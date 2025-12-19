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
    int delay_ms = 500;  // Начальная задержка 500 мс
    int paused = 0;      // 0 - игра идет, 1 - пауза
    int ch;
    
    // Инициализация ncurses
    initscr();
    cbreak();           // Не ждать Enter для ввода
    noecho();           // Не отображать введенные символы
    nodelay(stdscr, TRUE);  // Неблокирующий ввод
    keypad(stdscr, TRUE);   // Включаем обработку специальных клавиш
    curs_set(0);        // Скрываем курсор
    
    create_random_grid(grid);
    
    // Сохраняем начальное состояние в историю
    copy_grid(history[history_count], grid);
    history_count++;
    
    // Главный цикл
    for (int step = 0; step < steps; step++) {
        // Очищаем экран
        clear();
        
        // Выводим информацию
        mvprintw(0, 0, "=== ИГРА 'ЖИЗНЬ' (ncurses) ===");
        mvprintw(1, 0, "Шаг: %d | Задержка: %d мс | Состояние: %s", 
                step, delay_ms, paused ? "ПАУЗА" : "ИГРА");
        mvprintw(2, 0, "Управление: A - быстрее, Z - медленнее, SPACE - пауза/продолжить");
        
        // Выводим поле
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                mvaddch(i + 4, j, grid[i][j]);
            }
        }
        
        // Обновляем экран
        refresh();
        
        // Обработка ввода (неблокирующий)
        ch = getch();
        switch(ch) {
            case 'a':
            case 'A':
                if (delay_ms > 50) {
                    delay_ms -= 50;
                }
                break;
            case 'z':
            case 'Z':
                if (delay_ms < 2000) {
                    delay_ms += 50;
                }
                break;
            case ' ':
                paused = !paused;
                break;
            case 'q':
            case 'Q':
                // Выход из игры
                endwin();
                printf("Игра завершена пользователем на шаге %d\n", step);
                return;
        }
        
        // Если игра на паузе - пропускаем расчет
        if (paused) {
            step--;  // Не считаем этот шаг
            usleep(100000);  // Короткая задержка для уменьшения нагрузки на CPU
            continue;
        }
        
        // 1. Все мертвы?
        bool alive_found = false;
        for (int i = 0; i < ROWS && !alive_found; i++) {
            for (int j = 0; j < COLS && !alive_found; j++) {
                if (grid[i][j] == ALIVE) alive_found = true;
            }
        }
        if (!alive_found) {
            endwin();
            printf("✅ ИГРА ОКОНЧЕНА: ВСЕ КЛЕТКИ МЕРТВЫ (шаг %d)\n", step);
            return;
        }
        
        // 2. Сохраняем для проверки стабильности
        char prev_grid[ROWS][COLS];
        copy_grid(prev_grid, grid);
        
        // 3. Делаем шаг вперед
        calculate_next_generation(grid);
        
        // 4. Проверяем стабильность
        bool stable = true;
        for (int i = 0; i < ROWS && stable; i++) {
            for (int j = 0; j < COLS && stable; j++) {
                if (grid[i][j] != prev_grid[i][j]) stable = false;
            }
        }
        if (stable) {
            endwin();
            printf("✅ ИГРА ОКОНЧЕНА: СТАБИЛЬНАЯ КОНФИГУРАЦИЯ (шаг %d)\n", step);
            return;
        }
        
        // 5. Проверяем периодичность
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
            endwin();
            printf("✅ ИГРА ОКОНЧЕНА: ПЕРИОДИЧЕСКАЯ КОНФИГУРАЦИЯ (шаг %d)\n", step);
            return;
        }
        
        // 6. Сохраняем новое состояние в историю
        if (history_count < HISTORY_SIZE) {
            copy_grid(history[history_count], grid);
            history_count++;
        } else {
            for (int h = 0; h < HISTORY_SIZE - 1; h++) {
                copy_grid(history[h], history[h + 1]);
            }
            copy_grid(history[HISTORY_SIZE - 1], grid);
        }
        
        // Задержка
        usleep(delay_ms * 1000);
    }
    
    // Завершение ncurses
    endwin();
    
    if (steps >= 0) {
        printf("Достигнут лимит %d шагов\n", steps);
}
}