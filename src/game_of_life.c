#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <unistd.h>

#define ROWS 25
#define COLS 80
#define ALIVE '#'
#define DEAD '.'
#define PROBABILITY 25

// Прототипы функций
void create_random_grid(char mas[25][80]);
int count_neighbors(char pole[25][80], int row, int col);
void calculate_next_generation(char pole[25][80]);
void output_grid_ncurses(char grid[25][80], int step, int delay_ms);
void test_loop_interactive();

int main(void){
    // Инициализируем ncurses в main
    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);
    
    test_loop_interactive();
    
    endwin();  // Завершаем ncurses
    return 0;
}

void create_random_grid(char mas[25][80]) {
    srand(time(NULL)); 
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            if (rand() % 100 < PROBABILITY) {
                mas[i][j] = ALIVE;
            } else {
                mas[i][j] = DEAD;
            }
        }
    }
}

int count_neighbors(char pole[25][80], int row, int col) {
    int count = 0;
    
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            
            int ni = (row + i + 25) % 25;
            int nj = (col + j + 80) % 80;
            
            if (pole[ni][nj] == ALIVE) {
                count++;
            }
        }
    }
    
    return count;
}

void calculate_next_generation(char pole[25][80]) {
    char next_pole[25][80];
    
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            int neighbors = count_neighbors(pole, i, j);
            
            if (pole[i][j] == ALIVE) {
                next_pole[i][j] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                next_pole[i][j] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }
    
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 80; j++) {
            pole[i][j] = next_pole[i][j];
        }
    }
}

// Новая функция для вывода через ncurses
void output_grid_ncurses(char grid[25][80], int step, int delay_ms) {
    // Очищаем область вывода (строки 0-3 и область поля)
    move(0, 0);
    clrtobot();  // Очищаем от текущей позиции до конца экрана
    
    // Выводим заголовок и информацию
    mvprintw(0, 0, "=== ИГРА 'ЖИЗНЬ' (ncurses) ===");
    mvprintw(1, 0, "Управление: A - быстрее, Z - медленнее, SPACE - выход");
    mvprintw(2, 0, "Шаг: %d | Задержка: %d мс", step, delay_ms);
    
    // Выводим верхнюю границу
    mvaddch(4, 0, '+');  // Левый верхний угол
    for (int j = 1; j <= COLS; j++) {
        mvaddch(4, j, '-');  // Верхняя граница
    }
    mvaddch(4, COLS + 1, '+');  // Правый верхний угол
    
    // Выводим поле с боковыми границами
    for (int i = 0; i < ROWS; i++) {
        mvaddch(i + 5, 0, '|');  // Левая граница
        for (int j = 0; j < COLS; j++) {
            mvaddch(i + 5, j + 1, grid[i][j]);
        }
        mvaddch(i + 5, COLS + 1, '|');  // Правая граница
    }
    
    // Выводим нижнюю границу
    mvaddch(ROWS + 5, 0, '+');  // Левый нижний угол
    for (int j = 1; j <= COLS; j++) {
        mvaddch(ROWS + 5, j, '-');  // Нижняя граница
    }
    mvaddch(ROWS + 5, COLS + 1, '+');  // Правый нижний угол
    
    // Обновляем экран
    refresh();
}

void test_loop_interactive() {
    char grid[25][80];
    int step = 0;
    int delay_ms = 100;  // Начальная задержка 100 мс
    int game_active = 1;
    int ch;
    
    create_random_grid(grid);
    
    while (game_active) {
        // Выводим текущее состояние через отдельную функцию
        output_grid_ncurses(grid, step, delay_ms);
        
        // Обрабатываем ввод (неблокирующий)
        ch = getch();
        switch(ch) {
            case 'a':
            case 'A':
                if (delay_ms > 10) {
                    delay_ms -= 10;  // Увеличиваем скорость (уменьшаем задержку)
                }
                break;
                
            case 'z':
            case 'Z':
                if (delay_ms < 1000) {
                    delay_ms += 10;  // Уменьшаем скорость (увеличиваем задержку)
                }
                break;
                
            case ' ':
                game_active = 0;  // Выход из игры
                break;
        }
        
        // Рассчитываем следующее поколение
        calculate_next_generation(grid);
        
        // Задержка с текущими настройками
        usleep(delay_ms * 1000);
        step++;
    }
    
    // Выводим финальное сообщение перед выходом
    //clear();
    mvprintw(0, 0, "Игра завершена!");
    mvprintw(1, 0, "Всего шагов: %d", step);
    mvprintw(2, 0, "Нажмите любую клавишу для выхода...");
    refresh();
    timeout(-1);  // Блокирующий ввод
    getch();
}