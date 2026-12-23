#define MY_COLOR_RESET   "\033[0m"
#define MY_COLOR_RED     "\033[31m"
#define MY_COLOR_GREEN   "\033[32m"
#define MY_COLOR_YELLOW  "\033[33m"
#define MY_COLOR_BLUE    "\033[34m"
#define MY_COLOR_MAGENTA "\033[35m"
#define MY_COLOR_CYAN    "\033[36m"
#define MY_COLOR_WHITE   "\033[37m"
#define MY_BOLD_RED      "\033[1;31m"
#define MY_BOLD_GREEN    "\033[1;32m"
#define MY_BOLD_YELLOW   "\033[1;33m"
#define HEIGHT 20
#define WIDTH 60
enum Direction{
    UP,
    DOWN,
    RIGHT,
    LEFT,
    STOP
};
int score;
int fruitx, fruity;
int headx, heady;
int tail_length;
int tailx[100];
int taily[100];
enum Direction dir;
#include<stdio.h>
#include<stdlib.h>
#include<termios.h>
#include<unistd.h>
#include<time.h>
void clear_screen();
void set_terminal_attributes();
void reset_terminal_attributes();
struct termios old_props;
void setup();
void draw();
int input_available();
void game_play();
void input();
int main()
{
   srand(time(NULL));
   set_terminal_attributes();
   setup();
   while(1)
   {
     draw();
     input();
     game_play();
     int sleep_time = 3000000 / (score != 0 ? score: 5);
     usleep(sleep_time);
   }
   exit(0);
   return 0;
}
void game_play()
{
    int x = headx, y = heady;
    for(int i = tail_length -1; i>0; i--)
    { 
        tailx[i] = tailx[i-1];
        taily[i] = taily[i-1];
    }
    tailx[0] = headx;
    taily[0] = heady;
   switch(dir)
   {
    case UP:
    heady--;
    break;
    case DOWN:
    heady++;
    break;
    case RIGHT:
    headx++;
    break;
    case LEFT:
    headx--;
    break;
    case STOP:
    // کچھ بھی میٹ کرو ۔
    break;
    default:
    printf(MY_COLOR_RED"\nERROR 313: Direction invalid" MY_COLOR_RESET);
   }
   if(headx < 0)
   {
    headx = WIDTH-1;
   }
   else if(headx >= WIDTH)
   {
    headx = 0;
   }
   if(heady < 0)
   {
      heady = HEIGHT-1;
   }
   else if(heady >= HEIGHT)
   {
    heady = 0;
   }
   if(headx == fruitx && heady == fruity)
   {
    score += 10;
    tail_length++;
    fruitx = rand() % WIDTH;
    fruity = rand() % HEIGHT;
   }
}
void set_terminal_attributes()
{
     //Change terminal properties
    tcgetattr(STDIN_FILENO, &old_props);
    atexit(reset_terminal_attributes);
    struct termios new_props = old_props;
    new_props = old_props;
    new_props.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_props);
}
void reset_terminal_attributes()
{
     tcsetattr(STDIN_FILENO, TCSANOW, &old_props);
}
void clear_screen()
{
    #ifdef _Win32
    system("cls");
    #else
     system("clear");
    #endif
}
void setup()
{
    headx = WIDTH/2;
    heady = HEIGHT/2;
    fruitx = rand() % WIDTH;
    fruity = rand() % HEIGHT;
    dir = STOP;
    score = 0;
    tail_length = 0;
}
void draw()
{
    clear_screen();
    printf(MY_COLOR_CYAN "\n\n\t*****   WELCOME TO THE SNAKE GAME   *****\n" MY_COLOR_RESET);
    printf("\n");
    for(int i = 0; i < WIDTH + 2; i++)
    {
        printf(MY_COLOR_YELLOW"#" MY_COLOR_RESET);
    }
    for(int i = 0; i < HEIGHT; i++)
    {
        printf(MY_COLOR_YELLOW "\n#" MY_COLOR_RESET);
        for(int j = 0; j < WIDTH; j++)
        {
            if(i == heady && j == headx)
            {
                printf(MY_COLOR_GREEN "*" MY_COLOR_RESET);
            }
            else if(i == fruity && j == fruitx)
            {
                printf(MY_COLOR_RED"*" MY_COLOR_RESET);
            }
            else{
                int tailfound = 0;
                for(int k = 0; k < tail_length; k++)
                {
                    if(tailx[k] == j && taily[k] == i)
                    {
                        printf(MY_COLOR_BLUE"*"MY_COLOR_RESET);
                        tailfound = 1;
                        break;
                    }
                }
                if(!tailfound)
                {
                printf(" ");
            }
        }
        }
        printf(MY_COLOR_YELLOW "#" MY_COLOR_RESET);
    }
    printf("\n");
    for(int i = 0; i < WIDTH + 2; i++)
    {
        printf(MY_COLOR_YELLOW "#" MY_COLOR_RESET);
    }
    printf(MY_COLOR_RED"\nScore: %d" MY_COLOR_RESET, score);
}
int input_available()
{
    // is the input available from the keyboard ?
    //کیا انپٹ دیا گیا حیا کی نہیں؟ 
    struct timeval tv = {0L, 0L};
    fd_set fds;
    FD_SET(0, &fds);
    return select(1, &fds, NULL, NULL, &tv);
}
void input()
{
    if(input_available())
    {
        char ch = getchar();
        switch(ch)
        {
            case 'a':
            dir = LEFT;
            break;
            case 's':
            dir = DOWN;
            break;
            case 'w':
            dir = UP;
            break;
            case 'd':
            dir = RIGHT;
            break;
            case 'x':
            exit(0);
            break;
            default:
            exit(0);
        }
    }
}



