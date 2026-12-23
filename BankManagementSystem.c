#include<stdio.h>
#include<string.h>
#define COLOR_GREEN "\033[32m"
#define COLOR_BLUE "\033[34m"
#define COLOR_RED "\033[31m"
#define COLOR_RESET "\033[0m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"
#define CREDENTIALS_LENGTH 50
const char* ACCOUNT_FILE = "account.dat";
void create_account();
void deposit_money();
void withdraw_money();
void check_balance();
typedef struct {
   char name[CREDENTIALS_LENGTH];
   int acc_no;
   float balance;
} Account;
int main()
{
    while(1)
    {
        printf(COLOR_GREEN"\n*** BANK MANAGEMENT SYSTEM ***" COLOR_RESET);
        printf(COLOR_CYAN "\n1. Create Account\n2. Deposit Money\n3. Withdraw Money\n4. Check Balance\n5. Exit\n" COLOR_RESET);
        printf(COLOR_BLUE"Select an option: " COLOR_RESET);
        int option = 0;
        scanf("%d", &option);
        switch(option)
        {
            case 1:
            create_account();
            break;
            case 2:
            deposit_money();
            break;
            case 3:
            withdraw_money();
            break;
            case 4:
            check_balance();
            break;
            case 5:
            printf(COLOR_YELLOW "\nSession terminated\nConnection closed successfully\n" COLOR_RESET);
            return 0;
            break;
            default:
            printf(COLOR_RED "\nInvalid value. Please try again\n" COLOR_RESET);
        }
    }
    return 0;
}
void create_account()
{
   Account acc;
   FILE* file = fopen(ACCOUNT_FILE, "ab+");
   if(file == NULL)
   {
    printf(COLOR_RED "\nError 313: Unable to open file" COLOR_RESET);
    return;
   }
   char c;
   do
   {
    c = getchar();
   }while(c != '\n' && c != EOF);
   printf(COLOR_BLUE"Enter the account holder's name: " COLOR_RESET);
   fgets(acc.name, CREDENTIALS_LENGTH, stdin);
   int ind = strcspn(acc.name, "\n");
   acc.name[ind] = '\0';
   printf(COLOR_BLUE "Enter the account number: " COLOR_RESET);
   scanf("%d", &acc.acc_no);
   acc.balance = 0.0;
   fwrite(&acc, sizeof(acc), 1, file);
   fclose(file);
   printf(COLOR_YELLOW "\nAccount created successfully!\n" COLOR_RESET);
}
void deposit_money()
{
  FILE* file = fopen(ACCOUNT_FILE, "rb+");
    if(file==NULL)
    {
        printf(COLOR_RED "\nError 313: Unable to open file" COLOR_RESET);
        return;
    }
    int acc_no;
    float money;
    Account acc_read;
    printf(COLOR_BLUE"Enter the account number: " COLOR_RESET);
    scanf("%d", &acc_no);
    printf(COLOR_BLUE "Enter the amount to be deposited: " COLOR_RESET);
    scanf("%f", &money);
    while(fread(&acc_read, sizeof(acc_read), 1, file))
    {
      if(acc_read.acc_no == acc_no)
      {
        printf(COLOR_RED "\nAre you sure you want to deposit money in this account (y/n)?: "COLOR_RESET);
        char option;
        scanf(" %c", &option);
        if(option =='y')
        {
        acc_read.balance+=money;
        fseek(file, -sizeof(acc_read), SEEK_CUR);
          // کو ایک پیچھے کرنے کے لئے یہ جو سائز ہے اتنا و- سائن اسے ہوا ہے نیگیٹو ڈائریکشن میں جانے کے لئے Cursor
        fwrite(&acc_read, sizeof(acc_read), 1, file);
        fclose(file);
        printf(COLOR_YELLOW "\nAmount deposited successfully\nCurrent Balance: Rs.%f\n" COLOR_RESET, acc_read.balance);
        return;
       }
       else
       {
        printf(COLOR_RED "Transaction Cancelled\n"COLOR_RESET);
        return;
       }
       }
       }
       printf(COLOR_RED"Money could not be deposited as account %d was not found in records\n"COLOR_RESET, acc_no);
       }
void withdraw_money()
{
    FILE* file = fopen(ACCOUNT_FILE, "rb+");
    if(file==NULL)
    {
        printf(COLOR_RED "\nError 313: Unable to open file" COLOR_RESET);
        return;
    }
    int acc_no;
    float money;
    Account acc_read;
    printf(COLOR_BLUE"Enter the account number: " COLOR_RESET);
    scanf("%d", &acc_no);
    printf(COLOR_BLUE "Enter the amount to be withdrawn: " COLOR_RESET);
    scanf("%f", &money);
    while(fread(&acc_read, sizeof(acc_read), 1, file))
    {
        if(acc_read.acc_no == acc_no)
        {
        printf(COLOR_RED "\nAre you sure you want to withdraw money from this account (y/n)?: "COLOR_RESET);
        char option;
        scanf(" %c", &option);
        if(option =='y')
        {
            if(acc_read.balance>=money)
            {
        acc_read.balance-=money;
        fseek(file, -sizeof(acc_read), SEEK_CUR);
          // کو ایک پیچھے کرنے کے لئے یہ جو سائز ہے اتنا و- سائن اسے ہوا ہے نیگیٹو ڈائریکشن میں جانے کے لئے Cursor
        fwrite(&acc_read, sizeof(acc_read), 1, file);
        fclose(file);
        printf(COLOR_YELLOW "\nAmount withdrawn successfully\nCurrent Balance: Rs.%f\n" COLOR_RESET, acc_read.balance);
        return;
        }
        else
        {
            printf(COLOR_RED"\nTransaction not possible\nAccount %d does not have enough money\n" COLOR_RESET, acc_no);
            return;
        }
    }
        else
        {
        printf(COLOR_RED "Transaction Cancelled\n"COLOR_RESET);
        return;
        }
    }
}
 printf(COLOR_RED"Money could not be withdrawn as account %d was not found in the records\n"COLOR_RESET, acc_no);

}
void check_balance()
{
    FILE* file = fopen(ACCOUNT_FILE, "rb");
    if(file==NULL)
    {
         printf(COLOR_RED "\nError 313: Unable to open file" COLOR_RESET);
        return;
    }
    int acc_no;
    printf(COLOR_BLUE"Enter the account number: " COLOR_RESET);
    scanf("%d", &acc_no);
    Account acc_read;
    while(fread(&acc_read, sizeof(acc_read), 1, file))
    {
        if(acc_read.acc_no == acc_no)
        {
        printf(COLOR_YELLOW"\nCurrent Balance: Rs. %2f\n" COLOR_RESET, acc_read.balance);
        fclose(file);
        return;
        }
    }
    fclose(file);
    printf(COLOR_RED"\nAccount Number %d not found\n"COLOR_RESET, acc_no);
}