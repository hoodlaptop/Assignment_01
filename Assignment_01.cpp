#include <iostream>
#include <cstdio>

enum MenuSelect
{
    EXIT = 0,
    HP_UP = 1,
    MP_UP = 2,
    ATT_UP = 3,
    DEF_UP = 4,
    STAT_LOOK = 5,
    LEV_UP = 6
};

void SetStatus(int status[]);
void ShowMenu(int status[], int* p_HPPotion, int* p_MPPotion);
void setPotion(int count, int* p_HPPotion, int* p_MPPotion);
void usePotion(int* stat, int* potion, const char* statName);

int main()
{
    int status[4] = { 0, };
    int count = 5, HPPotion, MPPotion;
    SetStatus(status);
    setPotion(count, &HPPotion, &MPPotion);
    ShowMenu(status, &HPPotion, &MPPotion);
}

void SetStatus(int status[])
{
    do
    {
        printf("Please enter HP and MP: ");
        scanf_s("%d", &status[0]);
        scanf_s("%d", &status[1]);
        if (status[0] <= 50 || status[1] <= 50)
            printf("Invalid value entered, please re-enter\n");
    } while (status[0] <= 50 || status[1] <= 50);

    do
    {
        printf("Please input your attack and defense: ");
        scanf_s("%d", &status[2]);
        scanf_s("%d", &status[3]);
        if (status[2] <= 0 || status[3] <= 0)
            printf("Invalid value entered, please re-enter\n");
    } while (status[2] <= 0 || status[3] <= 0);
}

void usePotion(int* stat, int* potion, const char* statName)
{
    if (*potion > 0)
    {
        *stat += 20;
        (*potion)--;
        printf("* %s increased by 20. 1 potion consumed.\n", statName);
        printf("  Current %s: %d  Potions left: %d\n", statName, *stat, *potion);
    }
    else
    {
        printf("* Not enough potions!\n");
    }
}

void ShowMenu(int status[], int* p_HPPotion, int* p_MPPotion)
{
    int select;
    do
    {
        printf("\n=============================================\n");
        printf("        <Stat Management System>\n");
        printf("  1. HP UP\n");
        printf("  2. MP UP\n");
        printf("  3. Attack UP\n");
        printf("  4. Defense UP\n");
        printf("  5. Current Status\n");
        printf("  6. Level UP\n");
        printf("  0. Exit\n");
        printf("=============================================\n");
        printf("Please select a number: ");
        scanf_s("%d", &select);

        switch (select)
        {
        case HP_UP:
            usePotion(&status[0], p_HPPotion, "HP");
            break;
        case MP_UP:
            usePotion(&status[1], p_MPPotion, "MP");
            break;
        case ATT_UP:
            status[2] <<= 1;
            printf("* Attack doubled!\n");
            printf("  Current Attack: %d\n", status[2]);
            break;
        case DEF_UP:
            status[3] *= 2;
            printf("* Defense doubled!\n");
            printf("  Current Defense: %d\n", status[3]);
            break;
        case STAT_LOOK:
            printf("* HP: %d, MP: %d, Attack: %d, Defense: %d\n",
                status[0], status[1], status[2], status[3]);
            break;
        case LEV_UP:
            (*p_HPPotion)++;
            (*p_MPPotion)++;
            printf("* Level Up! HP/MP potions granted.\n");
            printf("  HP/MP Potions left: %d/%d\n",
                *p_HPPotion, *p_MPPotion);
            break;
        case EXIT:
            printf("Exiting program.\n");
            break;
        default:
            printf("* Invalid input!\n");
            break;
        }
    } while (select != EXIT);
}

void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
    *p_HPPotion = count;
    *p_MPPotion = count;
    printf("Potion has been given.(%d HP and MP potions each)\n", count);
}