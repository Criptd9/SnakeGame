#pragma once
#include "game_functions.h"
#include <string>

enum DeathCause {WALL, TAIL};

void GameOverScreen(DeathCause death_cause, int score, std::fstream &file, std::string file_name);

void WinScreen(int score, std::fstream &file, std::string file_name);