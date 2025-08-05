#pragma once
#include "utility_functions.h"
#include "snake.h"
#include "apple.h"
#include <string>

void DrawMap(const int ROW, const int COL);

void init_function(int &score, Snake &snake, Apple &apple, const int ROW, const int COL);

void DrawFunction(bool run, std::vector<EmptySpace*>&empty_space_vector, Apple apple, std::vector<Tail*>tail_vector, Snake snake, int score, const int ROW, const int COL);

int GetScoreFromFile(std::fstream &file, std::string file_name);

void SetNewScore(std::fstream &file, int new_score, std::string file_name);

void CheckScore(int new_score, std::fstream &file, std::string file_name);