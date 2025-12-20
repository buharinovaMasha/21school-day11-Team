#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 25  // ряд
#define COLS 80  // столбцы
#define ALIVE '#'
#define DEAD '.'
#define PROBABILITY 25

void create_random_grid(char mas[25][80]);
int count_neighbors(char pole[25][80], int row, int col);
void calculate_next_generation(char pole[25][80]);
void output_grid_ncurses(char grid[25][80], int step, int delay_ms);
void test_loop_interactive(FILE *file, char grid[25][80]);  // основной игровой режим

int main() {
    char grid[25][80];  // двухмерный массив сетка
    int c = 0;
    FILE *file = NULL;
    printf("Enter number of state 1-5\n");  // выбор статовой конфигурации клеток из 5 файлов
    scanf("%d", &c);

    switch (c) {
        case 1:
            file = fopen("1.txt", "r");  // открывает файл для чтения режим чтение -r
            break;
        case 2:
            file = fopen("2.txt", "r");
            break;
        case 3:
            file = fopen("3.txt", "r");
            break;
        case 4:
            file = fopen("4.txt", "r");
            break;
        case 5:
            file = fopen("5.txt", "r");
            break;
        default:
            printf("Ошибка: число должно быть от 1 до 5\n");
            return 1;
    }
    if (file == NULL) {
        printf("Ошибка открытия файла\n");  // проверка если файл не найден в директории возращает null
        return 1;
    }
    SCREEN *screen =
        newterm(NULL, stdout,
                stdin);  // Инициализируем ncurses в main вместо прямого initscr() null - тип автоопределение
    if (!screen) return 1;  // проверка если терминал не создался

    set_term(screen);  // установка создановго нового экрана текущим
    cbreak();          // символы поступают сразу без enter
    noecho();          // не отображаем вводимые символы
    nodelay(stdscr, TRUE);  // неблокирующий ввод не ждет нажатия клавиши - игра продолжается
    curs_set(0);            // видимость курсора 0-невидимый

    test_loop_interactive(file, grid);  //
    fclose(file);                       // закрытие файла
    file = NULL;
    reset_shell_mode();  // Восстановить оригинальный shell режим
    reset_prog_mode();   // Восстановить настройки ДО ncurses
    endwin();            // выключение интерактивного режима
    delscreen(screen);   // удаление SCREEN структуры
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

void output_grid_ncurses(char grid[25][80], int step, int delay_ms) {
    // Очищаем область вывода (строки 0-3 и область поля)
    move(0, 0);  // установка курсора на 0 по y и x
    clrtobot();  // Очищаем от текущей позиции до конца экрана

    // Выводим заголовок и информацию
    mvprintw(0, 0, "===  'GAME LIFE' ===");  // перемещение на позицю 0,0 и вывод символов
    mvprintw(1, 0, "Control: A - faster, Z - slower, SPACE - exit");
    mvprintw(2, 0, "Step: %d | Delay: %d ms", step, delay_ms);

    // Выводим верхнюю границу
    mvaddch(4, 0, '+');  // Левый верхний угол вывод одного символа в конкретнуюю позицию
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

    refresh();  // обвноление экрана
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
        volatile clock_t start_wait = clock();
        while (clock() - start_wait < wait_time) {
            // Ожидание
        }
    }

    last_frame_time = clock();
}

void test_loop_interactive(FILE *file, char grid[25][80]) {
    int step = 0;         // счечик поколнений
    int delay_ms = 100;   // Начальная задержка между поколениями 100 мс
    int game_active = 1;  // флаг работы игры 1-работает, 0-завершить
    int ch = 0;
    int skip_counter = 0;   // пропущенные кадры
    int row = 0;            // текущая строка при чтении файла
    char buffer[COLS + 2];  // +2 для символов новой строки и нуль-терминатора (буфер для чтения строк)
    while (row < ROWS && fgets(buffer, sizeof(buffer), file) != NULL) {
        for (int col = 0; col < COLS && buffer[col] != '\n' && buffer[col] != '\0';
             col++) {  // Копируем символы из буфера в матрицу
            grid[row][col] = buffer[col];
        }
        row++;
    }  // копируем символы (читает файл посрочно и заполняет матрицу grid)
    for (; row < ROWS; row++) {  // Если файл короче, заполняем оставшиеся строки
        for (int col = 0; col < COLS; col++) {
            grid[row][col] = '.';  // Или другой символ по умолчанию
        }
    }
    while (game_active) {  // основной игровой цикл
        output_grid_ncurses(grid, step, delay_ms);  // Выводим текущее состояние через отдельную функцию
        ch = getch();  // Обрабатываем ввод (неблокирующий)
        switch (ch) {  // обработка ввода
            case 'a':
                if (delay_ms > 10) delay_ms -= 10;
                break;
            case 'z':
                if (delay_ms < 1000) delay_ms += 10;
                break;
            case ' ':
                game_active = 0;
                break;
        }
        calculate_next_generation(grid);  // Рассчитываем следующее поколение - логика игры
        smart_delay_ms(delay_ms, &skip_counter);  // Умная задержка с отслеживанием пропущенных кадров
        step++;  // увеличиваем счетчик
    }
    mvprintw(0, 0, "'Game Over!");  // Выводим финальную статистику
    mvprintw(1, 0, "Total steps: %d", step);
    mvprintw(3, 0, "Press any button to exit...");
    refresh();    // обвноление экрана терминала
    timeout(-1);  // Переключаемся в блокирующий режим ввода
    getch();      // ждем нажатия любой клавиши перед выходом
}