#include<stdio.h>
#include<math.h>
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"
#define COLOR_RESET "\033[0m"
float value1 = 0, value2 = 0;
float result = 0;
void input_values();
void input_values()
{
   printf(COLOR_CYAN"Enter the first value: " COLOR_RESET);
   scanf("%f", &value1);
   printf(COLOR_CYAN "Enter the second value: " COLOR_RESET);
   scanf("%f", &value2);
}
int main()
{
    while(1)
    {
    printf(COLOR_GREEN "\n*** Simple Calculator ***\n" COLOR_RESET);
    printf(COLOR_CYAN "\nChoose any one of the following operations: \n");
    printf("1. Additon\n2. Substraction\n3. Multiplication\n4. Division\n5. Remainder\n6. Exponent(Power)\n7. Exit\n");
    printf("\nEnter your choice: " COLOR_RESET);
    int choice = 0;
    scanf("%d", & choice);
    switch(choice)
    {
        case 1:
        input_values();
        result = value1+value2;
        break;
        case 2:
        input_values();
        result = value1 - value2;
        break;
        case 3:
        input_values();
        result = value1 * value2;
        break;
        case 4:
        input_values();
        result = value1 / value2;
        break;
        case 5:
        input_values();
        result = fmod(value1 , value2);
        break;
        case 6:
        input_values();
        result = pow(value1, value2);
        break;
        case 7:
        printf(COLOR_YELLOW "\nSession Terminated\n" COLOR_RESET);
        return 0;
        break;
        default:
        printf(COLOR_YELLOW "\nInvalid value. Try again\n" COLOR_RESET);
    }
    if(choice < 7)
    printf(COLOR_YELLOW "Result: %.3f\n" COLOR_RESET, result);  
}
return 0;
}
