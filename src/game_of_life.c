#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
//#include <unistd.h>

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
    mvprintw(0, 0, "===  'GAME LIFE' ==="); 
    mvprintw(1, 0, "Control: A - faster, Z - slower, SPACE - exit");
    mvprintw(2, 0, "Step: %d | Delay: %d ms", step, delay_ms);
    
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

void smart_delay_ms(int milliseconds, int *skip_counter) {
    static clock_t last_frame_time = 0;
    clock_t current_time = clock();
    
    if (last_frame_time == 0) {
        last_frame_time = current_time;
        return;
    }
    
    clock_t target_delta = (clock_t)((double)milliseconds * CLOCKS_PER_SEC / 1000.0);
    clock_t actual_delta = current_time - last_frame_time;
    
    // Если отстаем больше чем на 2 кадра, пропускаем отрисовку
    if (actual_delta > target_delta * 2 && skip_counter != NULL) {
        (*skip_counter)++;
        last_frame_time = current_time;
        return;  // Пропускаем задержку, чтобы наверстать
    }
    
    // Нормальная задержка
    if (actual_delta < target_delta) {
        clock_t wait_time = target_delta - actual_delta;
        clock_t start_wait = clock();
        while (clock() - start_wait < wait_time) {
            // Ожидание
        }
    }
    
    last_frame_time = clock();
}

void test_loop_interactive() {
    char grid[25][80];
    int step = 0;
    int delay_ms = 100;  // Начальная задержка 100 мс
    int game_active = 1;
    int ch;
    int skip_counter = 0;

    FILE *file;
    int c;
    printf("Enter number of state 1-5\n");
    scanf("%d",&c);
    if (c==1)
    file = fopen("1.txt", "r");

    if (c==2)
    file = fopen("2.txt", "r");

    if (c==3)
    file = fopen("3.txt", "r");

    if (c==4)
    file = fopen("4.txt", "r");

    if (c==5)
    file = fopen("5.txt", "r");

    
    //FILE *file = fopen("5.txt", "r");
    if (!file) {
        perror("Ошибка открытия файла");
        return;
    }
    
    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    curs_set(0);

    int row = 0;
    char buffer[COLS + 2];  // +2 для символов новой строки и нуль-терминатора
    
    while (row < ROWS && fgets(buffer, sizeof(buffer), file) != NULL) {
        // Копируем символы из буфера в матрицу
        for (int col = 0; col < COLS && buffer[col] != '\n' && buffer[col] != '\0'; col++) {
            grid[row][col] = buffer[col];
        }
        row++;
    }
    
    // Если файл короче, заполняем оставшиеся строки
    for (; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            grid[row][col] = '.';  // Или другой символ по умолчанию
        }
    }
    
    while (game_active) {
        // Выводим текущее состояние через отдельную функцию
        output_grid_ncurses(grid, step, delay_ms);
        
        // Обрабатываем ввод (неблокирующий)
        ch = getch();
        switch(ch) {
            case 'a':
            case 'A':
                if (delay_ms > 10) {
                    delay_ms -= 10;
                }
                break;
                
            case 'z':
            case 'Z':
                if (delay_ms < 1000) {
                    delay_ms += 10;
                }
                break;
                
            case ' ':
                game_active = 0;
                break;
        }
        
        // Рассчитываем следующее поколение
        calculate_next_generation(grid);
        
        // Умная задержка с отслеживанием пропущенных кадров
        smart_delay_ms(delay_ms, &skip_counter);
        
        // Отладочная информация о пропущенных кадрах
        if (skip_counter > 0 && step % 100 == 0) {
            mvprintw(3, 0, "Skipped frames: %d", skip_counter);
        }
        
        step++;
    }
    
    // Выводим финальную статистику
    mvprintw(0, 0, "Game Over!");
    mvprintw(1, 0, "Total steps: %d", step);
    mvprintw(3, 0, "Press any button to exit...");
    refresh();
    timeout(-1);
    getch();
}