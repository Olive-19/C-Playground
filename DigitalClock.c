#include<stdio.h>
#include<stdlib.h>
//for line 64-69
#include<time.h>
#include <unistd.h>
#include<ncurses.h>
//to include sleep() function
#define MY_COLOR_GREEN "\033[32m"
#define MY_COLOR_BLUE "\033[34m"
#define MY_COLOR_RED "\033[31m"
#define MY_COLOR_RESET "\033[0m"
#define MY_COLOR_YELLOW "\033[33m"
#define MY_COLOR_CYAN "\033[36m"
char* fill_time(char*, int);
char* fill_date(char*);
void clear_star_screen();
int input_format();
int main()
{   
    int format = input_format();
    char time[50];
    char date[100];
    while(1){
    // printf("\033[H\033[J"); makes the menu disappear
    fill_time(time, format);
    fill_date(date);
    printf(MY_COLOR_CYAN "\nCurrent Time: %s", time);
    printf("\nDate: %s" MY_COLOR_RESET, date);
    // clear_star_screen(); causes flickering of the screen
    fflush(stdout);
    usleep(500000); //Sleep for 1 second
    printf("\033[2A");
    }
    return 0;
}
int input_format()
{  int format = 0;
    printf(MY_COLOR_GREEN "****************");
    printf("\nDIGITAL CLOCK\n");
    printf("****************\n" MY_COLOR_RESET);
    printf(MY_COLOR_YELLOW "Choose the time format: ");
    printf("\n1. 24 Hour Format\n2. 12 Hour format(default)\nEnter a choice(1/2): \n" MY_COLOR_RESET);
    scanf("%d", &format);
    return format;
}
char* fill_time(char* buffer, int format)
{
   time_t raw_time;
   struct tm* current_time;
   time(&raw_time);   
   current_time = localtime(&raw_time);
   if(format ==1)
   strftime(buffer, 50, "%H:%M:%S", current_time);
   else
   strftime(buffer, 50, "%I:%M:%S %p", current_time);
   return buffer;
}
char* fill_date(char* buffer)
{
    time_t raw_time;
   struct tm* current_time;
   time(&raw_time);   
   current_time = localtime(&raw_time);
   strftime(buffer, 50, "%A, %dth %B, %Y", current_time);
   return buffer;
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

/*
If you have gone through this code, answer the following questions to check how much u understood it.
Wrt this code, answer the following questions: 
1. What is the use of time() function, 
2. Why do we need to declare struct *current_time as a pointer, 
3. What is the localtime() function, 4. What is the use of strftime(), 
5. Explain every segment of this code, 
6. explain to me the function of every variable, answer all of this questions respectively.
*/