#include<stdio.h>
#include<stdlib.h>
void tower_of_hanoi(int n, char from_rod, char to_rod, char aux_rod);
void tower_of_hanoi(int n, char from_rod, char to_rod, char aux_rod)
{
    if(n == 1)
    {
        printf("Move disk 1 from rod %c to rod %c\n", from_rod, to_rod);
        return;
    }
    tower_of_hanoi(n-1, from_rod, aux_rod, to_rod);
    printf("Move disk %d from rod %c to rod %c\n", n, from_rod, to_rod);
    tower_of_hanoi(n-1, aux_rod, to_rod, from_rod);
}
int main()
{
    printf("----- TOWER OF HANOI -----\n");
    printf("Enter the number of disks to be shifted: ");
    int disks = 0;
    scanf("%d", &disks);
    if(disks<=0)
    {
        printf("Invalid input provided.\n");
        return 0;
    }
    tower_of_hanoi(disks, 'A', 'C', 'B');
    printf("---------------------------\n");
    return 0;
}