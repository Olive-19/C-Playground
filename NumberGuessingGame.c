#include<stdio.h>
#include<stdlib.h>
#include<time.h>
int main()
{
    int random = 0, guess = 0, number_guess = 0;
    printf("*** Number Guessing Game ***");
    srand(time(NULL));
    // یہ کام صرف ایک بار ہی کرنا ہوتا ہے 
    //random number generate کرنے کے لئے ہیوم کچھ ٹوہ چاہیے ہوگا ٹوہ ہم time کو لے لینگے 
    // اور اسکو توڑ مروڑ کے کوئی رینڈم نمبر بنا دیںگے 
    //srand() صرف ایک سید جنریٹ کرتا ہے
    // srand () - مطلب سیڈ رینڈم 
    random = (rand() % 100) + 1;
    // Generates a random integer from 1 to 100 by shifting the range of rand() % 100 (0–99) upward by 1.
    do
    {
        printf("\nEnter guess (1-100): ");
        scanf("%d", &guess);
        number_guess++;
        if(guess < random)
        {
            printf("Guess a larger number\n");
        }
        else if(guess > random)
        {
            printf("Guess a smaller number\n");
        }
        else
        {
            printf("\nCongratulations! You have successfully guessed the correct number in %d attempts\n", number_guess);
        }
    } while (guess != random);
    return 0;
}