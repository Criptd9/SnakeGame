#pragma once
#include "empty_space.h"

struct Apple{
    int x, y;

    char c_apple = '@';
    WORD color = FOREGROUND_RED;
};

std::vector<EmptySpace*> GenerateEmptySpace_Apple(std::vector<EmptySpace*>empty_space_vector, Apple apple);
Apple Init_Apple(Apple apple, const int ROW, const int COL);