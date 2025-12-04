#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <conio.h>

int width = 20, height = 10;
std::string BackBuffer;
std::string FrontBuffer;
int GameSpeed = 20;
int x, y, Fy, Fx;
int TailX[100], TailY[100], PrevY2, PrevX2, nTail, PrevX, PrevY;
int Score;
bool Exit = false;
bool DirectionBlock = false;

enum Direction
{
    LEFT,RIGHT,NONE,UP,DOWN
};
Direction Dir = NONE;
Direction GetDirection()
{
    if(_kbhit())
        switch (_getch())
        {
        case'a':return LEFT;
        case'd':return RIGHT;
        case'w':return UP;
        case's':return DOWN;
        }
    return NONE;
}
void Display()
{
    std::cout << "\x1b[H"; 
    BackBuffer.clear();
    for (int i = 0; i < width + 2; i++)
    {
        BackBuffer += "\033[34m-\033[0m";
    } 
    BackBuffer += '\n';
    for(int i = 0;i<height;i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (j == 0)
               BackBuffer += "\033[34m#\033[0m";
            if (i == y && j == x)
                BackBuffer += "\033[33mO\033[0m";
            else if (i == Fy && j == Fx)
                BackBuffer += "\033[32mF\033[0m";
            else
            {
                bool print = false;
                for (int k = 0; k < nTail; k++)
                {
                    if (TailX[k] == j && TailY[k] == i)
                    {
                        BackBuffer += "\033[31mo\033[0m";
                        print = true;
                        break;
                    }
                }
                if (!print)
                    BackBuffer += ' ';
            }
            if (j == width - 1)
               BackBuffer += "\033[34m#\033[0m";
        }
        BackBuffer += '\n';
    }
    for (int i = 0; i < width  + 2; i++)
        BackBuffer += "\033[34m-\033[0m";
    BackBuffer += '\n';
    BackBuffer += "\033[32mScore:\033[0m" + std::to_string(Score);
    BackBuffer += '\n';
    BackBuffer += "\033[33mTail:\033[0m" + std::to_string(nTail);
    BackBuffer += '\n';
    FrontBuffer = BackBuffer;
    std::cout << FrontBuffer;
}
void Input()
{
    Direction Pressed = GetDirection();
    if (Pressed != NONE)
        Dir = Pressed;
    switch (Dir)
    {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    }
}
void Logic()
{
    //Snake_Tail Logic
    PrevX = TailX[0];
    PrevY = TailY[0];
    TailX[0] = x;
    TailY[0] = y;
    for (int i = 1; i < nTail; i++)
    {
        PrevX2 = TailX[i];
        PrevY2 = TailY[i];
        TailX[i] = PrevX;
        TailY[i] = PrevY;
        PrevX = PrevX2;
        PrevY = PrevY2;
    }
    //Border Logic (Warp Around)
    if (x >= width) x = 0;
    if (x < 0) x = width - 1;
    if (y >= height) y = 0;
    if (y < 0) y = height - 1;
    // Collision Logic
    if (x == Fx && y == Fy)
    {
        Score += 50;
        Fx = rand() % width;
        Fy = rand() % height;
        nTail++;
    }
    // Collision Tail Check
    for (int i = 1; i < nTail; i++)
        if (TailX[i] == x && TailY[i] == y)
            Exit = true;
    //Direction Logic
    if (nTail > 0)
        DirectionBlock = true;
}
void Draw_Logic()
{
    std::srand((unsigned int)time(0));
    x = width / 2;
    y = height / 2;
    Fx = rand() % width;
    Fy = rand() % height;
}
void GameOver()
{
    system("cls");
    std::cout << "\033[31mGameOver!\033[0m";
    std::cout << "\n\033[32m1. Retry\033[0m";
    std::cout << "\n\033[31m2. Exit\033[0m";
    std::cout << "\nInput:";
}

int main()
{
    Draw_Logic();
    std::cout << "\x1b[2J";
    std::cout << "\x1b[?25l";
    while (1)
    {
        while (!Exit)
        {
            Input();
            Logic();
            Display();
            std::this_thread::sleep_for(std::chrono::milliseconds(70));
            
        }
        if (Exit)
        {
            GameOver();
            int Choice;
            std::cin >> Choice;
            switch (Choice)
            {
            case 1:
                nTail = 0;
                Dir = NONE;
                Score = 0;
                Exit = false;
                continue;
            case 2:
                return -1;
                break;
            }
        }
    }
    return 0;
}
