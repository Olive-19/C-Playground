#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include <time.h>
#define COLOR_GREEN "\033[32m"
#define COLOR_BLUE "\033[34m"
#define COLOR_RED "\033[31m"
#define COLOR_RESET "\033[0m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"
const int BAR_LENGTH = 50;
const int MAX_TASKS = 5;
typedef struct 
{
  int id; 
  int progress;
  int step;
}Task;
void print_bar(Task task);
void clear_star_screen();
int main()
{
    srand(time(NULL));
    Task tasks[MAX_TASKS];
    for(int i=0;i<MAX_TASKS;i++)
    {
        tasks[i].id = i+1;
        tasks[i].progress = 0;
        tasks[i].step = (rand() % 5) + 2;
    }
    clear_star_screen();
    int tasks_incomplete = 1;
    printf("\033[2J");
    while(tasks_incomplete)
    {
    tasks_incomplete = 0;
    printf("\033[H");
    //Redraw header every time
     printf(COLOR_GREEN "*********************************\033[K\n");
    printf("MULTIPLE-TASK PROGRESS BAR\033[K\n");
    printf("*********************************\033[K\n" COLOR_RESET);
     for(int i=0;i<MAX_TASKS;i++)
    {
        tasks[i].progress += tasks[i].step;
        if(tasks[i].progress>100)
        {
            tasks[i].progress = 100;
        }
        else if(tasks[i].progress < 100)
        {
            tasks_incomplete = 1;
        }
        print_bar(tasks[i]);
         
    } 
      sleep(1); //Sleep for 1 second
    }
    printf(COLOR_YELLOW "All tasks completed!" COLOR_RESET);
    return 0;
   }
   void print_bar(Task tasks)
   {
    int bars_to_show = (tasks.progress*BAR_LENGTH)/100;
    printf(COLOR_YELLOW "\nTask %d: [" COLOR_RESET, tasks.id);
    for(int i=0;i<BAR_LENGTH;i++)
    {
        if(i<bars_to_show)
    {
        printf(COLOR_BLUE "=" COLOR_RESET);
    }
    else
   {
    printf(" ");
   }
   } 
   printf(COLOR_YELLOW"] %d%%\n" COLOR_RESET, tasks.progress);
   }
void clear_star_screen()
{
    // printf("\n\n\n\n\n\n\n\n\n\n\n"); Aam Zindagi
    // Mentos Zindagi
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif

}