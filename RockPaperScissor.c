/*Snake, Water, Gun or Rock, Paper, Scissors is a game most of us have played
during our school times

WAP in C capable of playing this game with you.
Your program should be able to print the result after you choose snake/water or gun
*/
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define COLOR_GREEN "\033[32m"
#define COLOR_BLUE "\033[34m"
#define COLOR_RED "\033[31m"
#define COLOR_RESET "\033[0m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"
int main()
{
    //Initialize Random number generator
    srand(time(0));
    int player, computer = ((rand() %3) + 0);
    /* 
       0 --> Snake (Rock/Stone)
       1 --> Water (Paper)
       2 --> Gun (Scissor)
    */
   while(1)
   {
   printf(COLOR_GREEN "Welcome to Rock, Paper, Scissor\n" COLOR_RESET);
   printf(COLOR_CYAN "Choose 0 for Rock(Snake)\nChoose 1 for Paper(Water)\nChoose 2 for Scissor(Gun)\nChoose 3 to exit\n" COLOR_RESET);
   scanf("%d", &player);
   printf(COLOR_YELLOW"Computer chooses %d\n", computer);
   if(player ==0 && computer ==0)
   {
     printf("Its a draw\n");
   }
   else if (player ==0 && computer ==1)
   {
     printf("You Lose\n");
   }
   else if(player ==0 && computer ==2)
   {
     printf("You Win\n");
   }
   else if(player ==1 && computer ==0)
   {
    printf("You Win\n");
   }
   else if (player ==1 && computer ==1)
   {
     printf("Its a draw\n");
   }
   else if(player ==1 && computer ==2)
   {
     printf("You Lose\n");
   }
   else if(player ==2 && computer ==0)
   {
    printf("You Lose\n");
   }
   else if (player ==2 && computer ==1)
   {
     printf("You Win\n");
   }
   else if(player ==2 && computer ==2)
   {
     printf("Its a draw\n");
   }
   else if(player == 3)
   {
    printf("Session Terminated\n");
    return 0;
   }
   else
   {
   printf("Something went wrong\n");
   }
   printf("\n");
}
return 0;
}