#pragma once
#include <conio.h>
#include <atomic>
#include <thread>
#include <chrono>
#include <fstream>
#include "empty_space.h"

#define TAIL_SIZE 741

struct Snake{
    int x, y;

    enum Direction {STOP = 0, UP = 1, DOWN = -1, LEFT = 2, RIGHT = -2};
    Direction dir;

    const char head = 'O';
    const WORD color = FOREGROUND_GREEN;
};

struct Tail{
    int x, y;

    const char c_tail = 'o';
    const WORD color = FOREGROUND_GREEN;
};

std::vector<Tail*> EraseTail(std::vector<Tail*> tail_vector);

void ChangeDir(std::atomic<int>&dir, bool &run);

std::vector<EmptySpace*> GenerateEmptySpace_Snake(std::vector<EmptySpace*>empty_space_vector, Snake snake);

std::vector<EmptySpace*> GenerateEmptySpace_Tail(std::vector<Tail*>tail_vector, std::vector<EmptySpace*>empty_space_vector, int index);

std::vector<Tail*> MoveTail(std::vector<Tail*> tail_vector, std::vector<EmptySpace*>&empty_space_vector, Snake snake);

void OppositeCheck(std::atomic<int>&next_dir, Snake &snake);

void MoveSnake(Snake &snake);

void CheckWallCollision(int score, bool &run, Snake snake, const int ROW, const int COL, std::fstream &file, std::string file_name);

void CheckTailCollision(std::vector<Tail*> tail_vector, int score, bool &run, Snake snake, std::fstream &file, std::string file_name);

std::vector<Tail*> IncreaseTail(std::vector<Tail*> tail_vector,int &score, Snake snake);