#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <stdbool.h>

/**
 * @brief вычисляет значение функции по заданной формуле
 * @param x - значение переменной x
 * @return рассчитанное значение функции
 */
double getY(const double x);

/**
 * @brief проверяет, принадлежит ли значение x области определения функции(ОДЗ)
 * @param x - значение переменной x
 * @return true, если значение принадлежит ОДЗ, иначе false
 */
bool isODZ(const double x);

/**
 * @brief запрашивает у пользователя ввод значения и обрабатывает ошибки ввода
 * @param message - указатель на строку с приглашением к вводу
 * @return введенное пользователем значение
 */
double getValue(const char* message);

/**
 * @brief проверяет корректность шага
 * @param step - значение шага
 */
void checkStep(const double step);

/**
 * @brief проверяет корректность заданного отрезка
 * @param xbegin - начало отрезка
 * @param xend - конец отрезка
 */
void checkSegment(const double xbegin, const double xend);

/**
 * @brief вычисляет сумму ряда с заданной точностью
 * @param x - значение переменной x
 * @param e - заданная точность
 * @return сумма ряда
 */
double sumE(const double x, const double e);

/**
 * @brief точка входа в программу
 * @return 0 - если программа выполнена корректно
 */
int main()
{
    double xbegin = getValue("Enter xbegin: ");
    double xend = getValue("Enter xend: ");
    double step = getValue("Enter step: ");
    double e = getValue("Enter accuracy e: ");

    checkSegment(xbegin, xend);
    checkStep(step);

    for (int i = 0; xbegin + i * step <= xend + DBL_EPSILON; i++)
    {
        double x = xbegin + i * step;

        if (isODZ(x))
        {
            printf("x = %lf, exact = %lf, sum = %lf, y = %lf\n",
                   x, exp(2.0 * x), sumE(x, e), getY(x));
        }
        else
        {
            printf("x = %lf, y = not defined (out of ODZ)\n", x);
        }
    }

    return 0;
}

double getValue(const char* message)
{
    if (message != NULL)
    {
        printf("%s\n", message);
    }

    double value = 0;

    if (scanf("%lf", &value) != 1)
    {
        printf("Input error\n");
        exit(1);
    }

    return value;
}

bool isODZ(const double x)
{
    (void)x;
    return true;
}

void checkStep(const double step)
{
    if (step <= 0)
    {
        printf("Error, step have to be positive\n");
        exit(1);
    }
}

void checkSegment(const double xbegin, const double xend)
{
    if (xbegin > xend)
    {
        printf("Error, xbegin must be less than or equal to xend\n");
        exit(1);
    }
}

double getY(const double x)
{
    return exp(2.0 * x);
}

double sumE(const double x, const double e)
{
    double a = 1.0;
    double result = a;
    int i = 0;

    while (fabs(getY(x) - result) >= e)
    {
        i++;
        a *= (2.0 * x) / i;
        result += a;
    }

    return result;
}
