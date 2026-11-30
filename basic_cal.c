#include <stdio.h>
#include <stdbool.h>

float add(void);
float divide(void);
float multiply(void);
float subtract(void);

// Helpers
void divider(void);
void clear_buffer(void);
bool request_input(float *variable, const char *variable_type);
bool ask_continue(void);

int main(void)
{
    printf("Welcome to the basic calculator program version 1.0.");
    divider();

    printf("You can perform these operations:\n\t1. Add two numbers\n\t2. Subtract two numbers\n\t3. Multiply two numbers\n\t4. Divide two numbers");

    bool running = true;
    do
    {
        divider();
        printf("\nWhat operation do you want to perform?\n\t1 - Add\n\t2 - Subtract\n\t3 - Multiply\n\t4 - Divide\nEnter option: ");

        int user_selection = 0;
        int status;
        while ((status = scanf("%d", &user_selection)) != 1 || user_selection < 1 || user_selection > 4)
        {
            if (status == EOF)      // input closed (Ctrl+D / Ctrl+Z)
                return 0;
            clear_buffer();
            printf("Invalid input. Try again: ");
        }
        clear_buffer();             // drop leftover characters after the number

        switch (user_selection)
        {
            case 1: add();      break;
            case 2: subtract(); break;
            case 3: multiply(); break;
            case 4: divide();   break;
        }

        running = ask_continue();
    } while (running);

    printf("Goodbye!\n");
    return 0;
}

float add(void)
{
    float num1 = 0, num2 = 0;
    if (!request_input(&num1, "first number") || !request_input(&num2, "second number"))
        return 0;
    float result = num1 + num2;
    printf("%g + %g = %g\n", num1, num2, result);
    return result;
}

float subtract(void)
{
    float num1 = 0, num2 = 0;
    if (!request_input(&num1, "first number") || !request_input(&num2, "second number"))
        return 0;
    float result = num1 - num2;
    printf("%g - %g = %g\n", num1, num2, result);
    return result;
}

float multiply(void)
{
    float num1 = 0, num2 = 0;
    if (!request_input(&num1, "first number") || !request_input(&num2, "second number"))
        return 0;
    float result = num1 * num2;
    printf("%g x %g = %g\n", num1, num2, result);
    return result;
}

float divide(void)
{
    float numerator = 0.0f, denominator = 0.0f;

    if (!request_input(&numerator, "numerator"))
        return 0;

    do
    {
        if (!request_input(&denominator, "denominator"))
            return 0;
        if (denominator == 0.0f)
            printf("Denominator can't be zero.\n");
    } while (denominator == 0.0f);

    float result = numerator / denominator;
    printf("%g / %g = %g\n", numerator, denominator, result);
    return result;
}

void divider(void)
{
    printf("\n-------------------------------------------------\n");
}

void clear_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Returns false only if input is closed (EOF)
bool request_input(float *variable, const char *variable_type)
{
    printf("Enter the %s: ", variable_type);
    int status;
    while ((status = scanf("%f", variable)) != 1)
    {
        if (status == EOF)
            return false;
        clear_buffer();
        printf("Invalid input. Re-enter number: ");
    }
    clear_buffer();
    return true;
}

bool ask_continue(void)
{
    char answer;
    printf("\nPerform another calculation? (y/n): ");
    while (scanf(" %c", &answer) != 1 || (answer != 'y' && answer != 'Y' && answer != 'n' && answer != 'N'))
    {
        if (feof(stdin))
            return false;
        clear_buffer();
        printf("Please enter y or n: ");
    }
    clear_buffer();
    return answer == 'y' || answer == 'Y';
}