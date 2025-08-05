#include <iostream>
#include "headers/apple.h"

std::vector<EmptySpace*> GenerateEmptySpace_Apple(std::vector<EmptySpace*>empty_space_vector, Apple apple){
    EmptySpace* empty_space = new EmptySpace;

    empty_space->x = apple.x;
    empty_space->y = apple.y;

    empty_space_vector.push_back(empty_space);

    return empty_space_vector;
}

Apple Init_Apple(Apple apple, const int ROW, const int COL){
    apple.x = rand() % (ROW-1);
    apple.y = rand() % (COL-1);

    if(apple.x == 0){
        apple.x++;
    }
    if(apple.y == 0){
        apple.y++;
    }

    return apple;
}