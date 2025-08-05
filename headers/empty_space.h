#pragma once
#include <Windows.h>
#include <vector>

struct EmptySpace{
    int x, y;

    const char c_empty_space = ' ';
};

std::vector<EmptySpace*> EraseEmptySpaces(std::vector<EmptySpace*>empty_space_vector);