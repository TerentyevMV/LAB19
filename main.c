#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    char title[100];
    int year;
    char genre[50];
    int tracks;
    int duration;
} Album;

int task1();
double func(double x);
int task2();
int writefile(char* fname, Album* albums, int size);
int task3();
int main(void) {

    setlocale(LC_ALL, ".UTF-8");

    task1();
    task2();
    task3();
    return 0;
}

int task1() {

    char fname[20] = "number.txt";
    FILE* out;

    puts("Создание файла");

    if ((out = fopen(fname, "at")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    fprintf(out, "%.2f\n", 12.56);

    fclose(out);
    return 1;
}

double func(double x) {
    return x * x - 2 * x + 1;
}

int task2() {
    double a, b, step;
    int choice;
    FILE* f;
    char fname[] = "temp.txt";

    printf("Введите начало интервала a: ");
    scanf("%lf", &a);
    printf("Введите конец интервала b: ");
    scanf("%lf", &b);
    printf("Введите шаг табуляции h: ");
    scanf("%lf", &step);

    printf("Выберите действие: 1 - запись в новый файл, 2 - дозапись в существующий: ");
    scanf("%d", &choice);

    if (choice == 1) {
        f = fopen(fname, "wt");
        if (f == NULL) {
            printf("Ошибка открытия файла\n");
            return 1;
        }
    }
    else if (choice == 2) {
        f = fopen(fname, "at");
        if (f == NULL) {
            printf("Ошибка открытия файла\n");
            return 1;
        }
    }
    else {
        printf("Неверный выбор\n");
        return 1;
    }

    fprintf(f, "X\tY\n");
    for (double x = a; x <= b + 1e-9; x += step) {
        fprintf(f, "%.4f\t%.4f\n", x, func(x));
    }

    fclose(f);
    printf("Табуляция выполнена.\n");
    return 0;
}

int writefile(char* fname, Album* albums, int size) {
    FILE* out;
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 0;
    }

    for (int i = 0; i < size; i++) {
        fprintf(out, "Название:%-30s Год:%4d Стиль:%-20s Треков:%3d Длительность:%3d мин.\n",
            albums[i].title,
            albums[i].year,
            albums[i].genre,
            albums[i].tracks,
            albums[i].duration);
    }

    fclose(out);
    return 1;
}

int task3() {

    Album albums[5] = {
        { "Abbey Road", 1969, "Rock", 17, 47 },
        { "The Dark Side of the Moon", 1973, "Progressive Rock", 10, 43 },
        { "Thriller", 1982, "Pop", 9, 42 },
        { "Back in Black", 1980, "Hard Rock", 10, 42 },
        { "Master of Puppets", 1986, "Thrash Metal", 8, 54 }
    };

    char fname[20] = "albums.txt";

    if (writefile(fname, albums, 5)) {
        printf("Данные успешно записаны в файл %s\n", fname);
    }

    return 0;
}