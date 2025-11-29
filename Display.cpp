#include <iostream>
#include<conio.h>
#include<Windows.h>

int width = 20, height = 20;
int x, y;
int Fx, Fy;
int Score;
int nTail;
int TailX[100], TailY[100];
bool Exit = false;
enum Direction
{
	UP,DOWN,LEFT,RIGHT,NONE
};
Direction Dir = NONE;
void Display()
{
	for (int i = 0; i < width + 2; i++)
	{
		std::cout << '-';
	}
	std::cout << std::endl;
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			if (j == 0)
				std::cout << "#";
			if (i == y && j == x)
				std::cout << "\033[33m*\033[0m";
			else if (i == Fy && j == Fx)
				std::cout << "\033[32m&\033[0m";
			else
			{
				bool print = false;
				for (int k = 0; k < nTail; k++)
				{
					if (TailX[k] == j && TailY[k] == i)
					{
						std::cout << "\033[31mo\033[0m";
						print = true;
					}
				}
				if (!print)
					std::cout << " ";
			}


			if (j == width - 1)
				std::cout << "#";
		}
		std::cout << std::endl;
	}
	for (int i = 0; i < width + 2; i++)
		std::cout << '-';
	std::cout << std::endl;
	printf("\033[32mScore:%d\033[0m",Score);
     
}
Direction GetDirection()
{
	if (_kbhit())
		switch (_getch())
		{
		case'a':return LEFT;
		case'd':return RIGHT;
		case'w':return UP;
		case's':return DOWN;

		}
	return NONE;
}

void Input()
{
	int prevX = TailX[0];
	int prevY = TailY[0];
	int prev2X, prev2Y;
	TailX[0] = x;
	TailY[0] = y;
	for (int i = 1; i < nTail; i++)
	{
		prev2X = TailX[i];
		prev2Y = TailY[i];
		TailX[i] = prevX;
		TailY[i] = prevY;
		prevX = prev2X;
		prevY = prev2Y;
	}
	Direction Pressed = GetDirection();
	if (Pressed != NONE)
		Dir = Pressed;
	
	switch (Dir)
	{
	case UP:
		y--;
		break;
	case DOWN:
		y++;
		break;
	case LEFT:
		x--;
		break;
	case RIGHT:
		x++;
		break;
	default:
		break;
	}
}
void Logic()
{
	
	if (x == Fx && y == Fy)
	{
		Fy = rand() % 20;
		Fx = rand() % 20;
		Score += 50;
		nTail++;
	}
	for (int i = 0; i < nTail; i++)
		if (TailX[i] == x && TailY[i] == y)
			Exit = true;
	if (x >= width) x = 0; else if (x < 0) x = width - 1;
	if (y >= height) y = 0; else if (y < 0) y = height - 1;
		
}
int main()
{
	x = height / 2;
	y = width / 2;
	Fy = rand() % 20;
	Fx = rand() % 20;
	std::srand(time(0));
	while (true)
	{
		while (!Exit)
		{
			system("cls");
			Display();
			Input();
			Logic();
			Sleep(50);
		}
	}
	
}
