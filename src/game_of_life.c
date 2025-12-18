#include <stdio.h>
#include <ncurses.h>

#define HEIGHT 25
#define WIDTH 80
#define ALIVE '#'
#define DEAD ' '
#define PROBABILITY 25

int main(void){
    //initscr(); // Инициализировать ncurses
    //refresh(); // обновить экран
    char pole[25][80];
    // create_random_grid(pole);
    // output(pole);
    test_loop(1000,pole);
    //endwin(); // завершение работы с ncurses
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
    for (int i=0;i<25;i++){
        for (int j=0;j<85;j++){
            printw("%c ",mas[i][j]); //в библиотке ncerses
        }
    }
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

void test_loop(int steps,char mas[25][80]) {
    create_random_grid(mas);
    
    for (int step = 0; step < steps; step++) {
        printw("\n=== День %d ===\n", step); //в библиотеке ncurses printw
        
        // Выводим поле
        output(mas);
        
        // Расчет следующего поколения
        calculate_next_generation(mas);
        
        // Задержка
        sleep(1);  // 1 секунда между шагами
    }
}