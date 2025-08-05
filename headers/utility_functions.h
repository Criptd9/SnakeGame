#pragma once
#include <Windows.h>

#define ARROW_UP_KEY 72
#define ARROW_DOWN_KEY 80
#define ARROW_LEFT_KEY 75
#define ARROW_RIGHT_KEY 77
#define ENTER_KEY 13

void HideConsoleCursor();

void gotoxy(int x, int y);

void SetTextColor(WORD color);