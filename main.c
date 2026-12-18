/* Лаб. 19: работа с файлами */
#include <stdio.h>
#include <string.h>
#include <math.h>

/* ================= Задание 1: файл number.txt ================= */

/* А) Создание нового файла number.txt в текущей папке, запись цифры 5 */
int task1_a(void)
{
    char fname[20] = "number.txt";   /* имя файла */
    FILE *out;                       /* файл чисел */

    puts("Создание файла");
    if ((out = fopen(fname, "wt")) == NULL) {
        printf("Ошибка открытия файла для записи");
        return 1;
    }
    /********* начало работы с файлом **********/
    fprintf(out, "%d\n", 5);         /* ввод числа 5 в файл */
    /********* конец работы с файлом ***********/
    fclose(out);                     /* закрыть файл */
    return 0;
}

/* Б) и В) Дозапись числа 12,56 в конец файла (режим "at"), каждое число с новой строки */
int task1_bv(void)
{
    char fname[20] = "number.txt";
    FILE *out;

    puts("Дозапись в файл");
    if ((out = fopen(fname, "at")) == NULL) {
        printf("Ошибка открытия файла для записи");
        return 1;
    }
    /********* начало работы с файлом **********/
    fprintf(out, "%.2f\n", 12.56);   /* число 12.56 добавляется в конец файла */
    /********* конец работы с файлом ***********/
    fclose(out);
    return 0;
}

/* ================= Задание 2: табулирование функции в temp.txt ================= */
/* Вариант 4 (лаб. 8, зад. 2): y = 2^x - 2x^2 - 1, интервал [2; 4] */

static double f(double x)
{
    return pow(2, x) - 2 * x * x - 1;
}

/* Читает строку без перевода строки. 0 - конец ввода. */
static int read_line(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    if (!fgets(buf, size, stdin)) return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Читает вещественное число (допускается запятая), повторяет запрос при ошибке */
static int read_double(const char *prompt, double *v)
{
    char line[64];
    for (;;) {
        if (!read_line(prompt, line, sizeof line)) return 0;
        for (char *p = line; *p; p++)
            if (*p == ',') *p = '.';
        if (sscanf(line, "%lf", v) == 1) return 1;
        printf("  Ошибка: введите число\n");
    }
}

/* Вывод таблицы в поток (на экран или в файл) */
static void put_table(FILE *out, double a, double b, double h)
{
    int n = (int)floor((b - a) / h + 1e-9);   /* число шагов */
    fprintf(out, "Функция: y = 2^x - 2x^2 - 1, интервал [%g; %g], шаг %g\n", a, b, h);
    fprintf(out, "+------------+--------------+\n");
    fprintf(out, "|     x      |     f(x)     |\n");
    fprintf(out, "+------------+--------------+\n");
    for (int i = 0; i <= n; i++) {
        double x = a + i * h;
        fprintf(out, "| %10.4f | %12.4f |\n", x, f(x));
    }
    fprintf(out, "+------------+--------------+\n");
}

int task2(void)
{
    char fname[20] = "temp.txt";
    char line[16];
    int mode;
    double a, b, h;
    FILE *out;

    /* 1) В качестве приглашения к вводу выводим вычисляемую функцию */
    printf("Табулируемая функция: y = 2^x - 2x^2 - 1 (интервал по варианту [2; 4])\n");

    /* 2) Ввод интервала и шага табуляции */
    if (!read_double("Начало интервала a: ", &a)) return 1;
    for (;;) {
        if (!read_double("Конец интервала b: ", &b)) return 1;
        if (b > a) break;
        printf("  Ошибка: b должно быть больше a\n");
    }
    for (;;) {
        if (!read_double("Шаг табуляции h: ", &h)) return 1;
        if (h > 0 && (b - a) / h <= 1000000) break;
        printf("  Ошибка: шаг должен быть положительным (не более 1000000 точек)\n");
    }

    /* Выбор действия: запись в новый файл / дозапись в существующий */
    for (;;) {
        if (!read_line("1 - запись в новый файл, 2 - дозапись в существующий: ", line, sizeof line)) return 1;
        if (sscanf(line, "%d", &mode) == 1 && (mode == 1 || mode == 2)) break;
        printf("  Ошибка: введите 1 или 2\n");
    }

    if ((out = fopen(fname, mode == 1 ? "wt" : "at")) == NULL) {
        printf("Ошибка открытия файла для записи\n");
        return 1;
    }
    /* 3) Результаты оформляются в виде таблицы */
    put_table(stdout, a, b, h);
    if (mode == 2) fprintf(out, "\n");        /* пустая строка между таблицами */
    put_table(out, a, b, h);
    fclose(out);
    printf("Результат записан в файл %s\n", fname);
    return 0;
}

int main(void)
{
    char line[16];
    int choice;

    printf("1 - Задание 1А: создать number.txt и записать цифру\n");
    printf("2 - Задание 1Б, В: дописать число 12.56 в number.txt с новой строки\n");
    printf("3 - Задание 2: табулирование функции, запись в temp.txt\n");
    if (!read_line("Выбор: ", line, sizeof line) || sscanf(line, "%d", &choice) != 1) return 1;

    if (choice == 1) return task1_a();
    if (choice == 2) return task1_bv();
    if (choice == 3) return task2();
    printf("Неизвестный пункт\n");
    return 1;
}
