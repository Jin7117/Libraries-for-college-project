#include <stdio.h>

double power(double base, long long exponent)
{
    unsigned long long remaining;
    double result = 1.0;

    if (exponent < 0)
    {
        base = 1.0 / base;
        remaining = (unsigned long long)(-(exponent + 1)) + 1;
    }
    else
    {
        remaining = (unsigned long long)exponent;
    }

    while (remaining > 0)
    {
        if (remaining % 2 == 1)
        {
            result *= base;
        }
        base *= base;
        remaining /= 2;
    }

    return result;
}

int main()
{
    double base;
    long long exponent;

    printf("Enter the base: ");
    if (scanf("%lf", &base) != 1)
    {
        printf("Invalid base.\n");
        return 1;
    }

    printf("Enter an integer exponent: ");
    if (scanf("%lld", &exponent) != 1)
    {
        printf("Invalid exponent.\n");
        return 1;
    }
    if (base == 0.0 && exponent < 0)
    {
        printf("Zero cannot be raised to a negative exponent.\n");
        return 1;
    }

    printf("Result: %.10g\n", power(base, exponent));
    return 0;
}
