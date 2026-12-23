#include<stdio.h>
#include<string.h>
#include<unistd.h>
#include<termios.h> 
#define MAX_USERS 10
#define CREDENTIAL_LENGTH 30
#define COLOR_GREEN "\033[32m"
#define COLOR_BLUE "\033[34m"
#define COLOR_RED "\033[31m"
#define COLOR_RESET "\033[0m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"
typedef struct 
{
   char username[CREDENTIAL_LENGTH];
   char password[CREDENTIAL_LENGTH];
} User;
User users[MAX_USERS];
int user_count = 0;
void fix_fgets_input(char * string)
{
    int index = strcspn(string, "\n");
    //this function finds the index of the given character in the string
    string[index] = '\0';
    // ہٹا دیتا ہے اور اسکی جگہ 0\ لگا دیتا ہے \n یہ فنکشن 
}
void input_credentials(char* username, char* password)
{
    printf(COLOR_BLUE "Enter username: " COLOR_RESET);
    fgets(username, CREDENTIAL_LENGTH, stdin);
    //  لگا دیتا ہے \n یہ فنکشن اینڈ میں ایک 
    fix_fgets_input(username);
    printf(COLOR_BLUE "Enter password (masking enabled): "COLOR_RESET);
    fflush(stdout);
    // Changing terminal properties
    struct termios old_props, new_props;
    tcgetattr(STDIN_FILENO, &old_props);
    new_props = old_props;
    new_props.c_lflag = ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_props);
   
    // fgets(password, CREDENTIAL_LENGTH, stdin);
    // fix_fgets_input(password);
    // We take input from fgets when making was not enabled
    char ch;
    int i = 0;
    while((ch = getchar())!= '\n' && ch!= EOF)
    {
        if(ch == '\b' || ch == 127)
        {
        //127 is ASCII for delete (in macbook) and \b is for backspace (windows)
         if(i>0)
         {
         i--;
         fflush(stdout);
         }
         printf("\b \b");
         // ایک پیچھے چلا جاتا ہے cursor اسے 
         // جب ہم ایک پیچھے جا رہے ہے ٹوہ ہمارے کرسر میں اور دوسرے بیکسپیس سے ہم واپس آگئے 
        }
        else
        {
      password[i++] = ch;
      printf("*");
      fflush(stdout);
        }
    }
    password[i] = '\0';
    tcsetattr(STDIN_FILENO, TCSANOW, &old_props);
}
void register_user()
{
    if(user_count == MAX_USERS)
    {
        printf(COLOR_RED "Maximum %d users are supported. No more registrations are allowed\n" COLOR_RESET, MAX_USERS);
        return;
    }
    int new_index = user_count;
    printf(COLOR_GREEN "\nUser Registration Page\n" COLOR_RESET);
    printf(COLOR_CYAN "Register a new user\n" COLOR_RESET);
    input_credentials(users[new_index].username, users[new_index].password);
    user_count++;
    printf(COLOR_YELLOW "Registration successful\n" COLOR_RESET);
}
int login_user()
{
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];
    printf(COLOR_GREEN"\nUser Login Page\n" COLOR_RESET);
    input_credentials(username, password);
    for(int i = 0; i < user_count; i++)
    {
       if(strcmp(username, users[i].username) == 0 && strcmp(password, users[i].password) == 0)
       return i;
    }
    return -1;
    //Returns the user index or -1 signifying login not successful
} 
void delete_user()
{
    char confirm;
    int found_index = -1;
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];
    printf(COLOR_GREEN"\nUser Deletion Page\n" COLOR_RESET);
    printf(COLOR_CYAN "Delete user\n" COLOR_RESET);
    input_credentials(username, password);
    for(int i=0; i<user_count; i++)
    {
        if(strcmp(username, users[i].username)==0 && strcmp(password, users[i].password) == 0)
        {
        found_index = i;
        break;
        }
    }
    if(found_index!= -1)
    {   //Shifting elements to fill the gap
        printf(COLOR_RED"User %s found. Are you sure you want to delete the user ? (y/n): " COLOR_RESET, username);
        scanf("%c", &confirm);
        getchar();
        if(confirm == 'y'|| confirm == 'Y')
        {
        for(int i = found_index;i<user_count-1;i++)
        {
            users[i] = users[i+1];
        }
        user_count--;
        printf(COLOR_YELLOW "Deletion successful\nUser %s deleted successfully\n" COLOR_RESET, username);
        }
        else
        printf(COLOR_YELLOW"Deletion cancelled\n"COLOR_RESET);
    }
    else
    {
        printf(COLOR_YELLOW"User not registered or Incorrect username or password\n" COLOR_RESET);
    }
}
int main()
{
    int user_index = 0;
    while(1)
    {
    int option = 0;
    printf(COLOR_GREEN "\nWelcome to User Management System" COLOR_RESET);
    printf(COLOR_BLUE "\n1. Register\n2. Login\n3. Delete\n4. Exit\n" COLOR_RESET);
    printf(COLOR_YELLOW "Select an option: " COLOR_RESET);
    scanf("%d", &option);
    getchar();
    // consumes extra enter
    switch(option)
    {
        case 1:
        register_user();
        break;
        case 2:
        user_index = login_user();
        if(user_index >=0)
        {
         printf(COLOR_YELLOW"Login successful. Welcome %s\n" COLOR_RESET, users[user_index].username);
        }
        else
        {
            printf(COLOR_YELLOW"Login failed!\nIncorrect username or password\n" COLOR_RESET);
        }
        break;
        case 3:
        delete_user();
        break;
        case 4:
        printf(COLOR_GREEN "\nSession Terminated\n" COLOR_RESET);
        return 0;
        break;
        default:
        printf(COLOR_RED "\nInvalid option. Please try again\n" COLOR_RESET);
    }
    }
    return 0;
}
