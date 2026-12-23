#define COLOR_GREEN "\033[32m"
#define COLOR_BLUE "\033[34m"
#define COLOR_RED "\033[31m"
#define COLOR_RESET "\033[0m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"
#define BOARD_SIZE 3
#define X 'X'
#define O 'O'
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
typedef struct {
   int playerWon;
   int computerWon;
   int draw;
} Score;
int option;
Score score = {.playerWon = 0, .computerWon = 0, .draw = 0};
void input_difficulty();
void clear_screen();
void print_board(char board[BOARD_SIZE][BOARD_SIZE]);
void play_game();
void player_move(char board[BOARD_SIZE][BOARD_SIZE]);
void computer_move(char board[BOARD_SIZE][BOARD_SIZE]);
int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int column);
int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player);
int check_draw(char board[BOARD_SIZE][BOARD_SIZE]);
int main()
{
    srand(time(NULL));
    int choice = 0;
    do
    {
    input_difficulty();
    play_game();
    printf(COLOR_CYAN"\nDo you want to play again? (1 for yes, 0 for no): " COLOR_RESET);
    scanf("%d", &choice);
    clear_screen();
    } while (choice == 1);
    printf(COLOR_YELLOW "Thank You for playing."COLOR_RESET);
    return 0;
}
void input_difficulty()
{
    while(1)
    {
    printf(COLOR_GREEN "\n*** Tic Tac Toe ***\n" COLOR_RESET);
    printf(COLOR_CYAN "Select difficulty level: ");
    printf("\n1. Standard\n2. Difficult\n3. Exit\nSelect an option: " COLOR_RESET);
    scanf("%d", &option);
    if(option !=1 && option !=2 && option !=3)
    {
        printf(COLOR_RED "Invalid value. Enter choice (1/2)\n" COLOR_RESET);
    }
    else if(option == 3)
    {
        printf(COLOR_YELLOW "\nSession Terminated"COLOR_RESET);
        return;
    }
    else
    {
        return;
    }
    }
}
void clear_screen()
{
     #ifdef _Win32
     system("cls");
     #else
     system("clear");
     #endif
}
void print_board(char board[BOARD_SIZE][BOARD_SIZE])
{
   printf(COLOR_GREEN "\nScore - Player X: %d, Computer: %d, Draws: %d" COLOR_RESET, score.playerWon, score.computerWon, score.draw);
   printf(COLOR_CYAN "\nTic Tac Toe\n" COLOR_RESET);
   for(int i=0; i< BOARD_SIZE; i++)
   {
    printf("\n");
    for(int j=0;j<BOARD_SIZE;j++)
    {
        printf(" %c ", board[i][j]);
        if(j<BOARD_SIZE-1)
        printf(COLOR_BLUE "|" COLOR_RESET);
    }
    if(i < BOARD_SIZE-1)
    printf(COLOR_BLUE "\n---+---+---" COLOR_RESET);
   }
   printf("\n");
   
}
void play_game()
{
   char board[BOARD_SIZE][BOARD_SIZE] = {
    {' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '} 
    };
    
    char current_player = rand() % 2 == 0 ? X : O;
   
    while(1){
    clear_screen();
    print_board(board);
    if(current_player == X)
    {
       player_move(board);
       if(check_win(board, X))
       {
        score.playerWon++;
        clear_screen();
        print_board(board);
        printf(COLOR_YELLOW "\nPlayer X wins" COLOR_RESET);
        return;
       }

    }
    else
    {
      computer_move(board);
    //   player_move(board);
    //   print_board(board);
      if(check_win(board, O))
      {
        score.computerWon++;
        print_board(board);
        printf(COLOR_YELLOW "\nPlayer O wins"COLOR_RESET);
        return;
       }
    }

    if(check_draw(board))
    {
        score.draw++;
        printf("\nIt's a draw");
        return;
    }
// Switch players for the next turn
current_player = (current_player == X) ? O : X;
}
}
int is_valid_move(char board[BOARD_SIZE][BOARD_SIZE], int row, int column)
{
    return !(row<0||column<0||row>2||column>2|| board[row][column] != ' ');


}
void player_move(char board[BOARD_SIZE][BOARD_SIZE])
{
    int count = 0, x = 0, y = 0;
    //نواب فیچرز 
    for(int i=0;i<BOARD_SIZE;i++)
    {
        for(int j=0;j<BOARD_SIZE;j++)
        {
           if(board[i][j]==' ')
           {
           count++;
          x = i;
          y = j;   
        }
        }
    }
    if(count==1)
    {
        board[x][y] = X;
        clear_screen();
        print_board(board);
        return;
    }
    int row, column;
    do
    {
  printf(COLOR_CYAN "\nPlayer X turn" COLOR_RESET);
  printf(COLOR_CYAN "\nEnter row and column(1-3) for X: " COLOR_RESET);
  scanf("%d", &row);
  scanf("%d", &column);
  row--; column--;
  //converting to zero-based index
} while(!is_valid_move(board, row, column));
board[row][column] = X;
}
void computer_move(char board[BOARD_SIZE][BOARD_SIZE])
{
     for(int i=0;i<BOARD_SIZE;i++)
     {
        for(int j=0;j<BOARD_SIZE;j++)
        {
            if(board[i][j] == ' ')
            {
                board[i][j] = O;
                if(check_win(board, O))
                return;
                else
                board[i][j] = ' ';
            }
        }
     }
      for(int i=0;i<BOARD_SIZE;i++)
     {
        for(int j=0;j<BOARD_SIZE;j++)
        {
            if(board[i][j] == ' ')
            {
                board[i][j] = X;
                if(check_win(board, X)){
                board[i][j] = O;
                return;
                }
                else
                board[i][j] = ' ';
            }
        }
     }
    
    if(option == 2)
    { 
       if(board[1][1]==' ')
       {
        board[1][1] = O;
        return;
       }

       int corner[4][2] = {{0,0}, {0,2}, {2,0}, {2,2}};
       for(int i=0;i<4;i++)
       {
        if(board[corner[i][0]][corner[i][1]]==' ')
        {
            board[corner[i][0]][corner[i][1]] = O;
            return;
        }
       }
    }
int r, c;
    do {
        r = rand() % 3;
        c = rand() % 3;
    } while (board[r][c] != ' '); 
    
    board[r][c] = O;
      int count = 0, x = 0, y = 0;
    if(count==1)
    {
        board[x][y] = O;
        clear_screen();
        print_board(board);
        return;
    }
}

int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
       
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
       
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
            return 1;
        }
    }

    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

int check_draw(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // If there is any empty space (' '), the game is not a draw yet
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1; // Board is full
}
// int check_win(char board[BOARD_SIZE][BOARD_SIZE], char player)
// {
//     for(int i=0;i<BOARD_SIZE;i++)
//     {
//         if(board[i][0]==player && board[i][1]==player && board[i][2]==player)
//         {
//             return 1;
//         }
//         if(board[0][i]==player && board[1][i]==player && board[2][i]==player)
//         {
//             return 1;
//         }
//     }
// }