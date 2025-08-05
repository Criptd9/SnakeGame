#include <iostream>
#include "headers/ui.h"

void GameOverScreen(DeathCause death_cause, int score, std::fstream &file, std::string file_name){
    CheckScore(score, file, file_name);

    system("cls");
    SetTextColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
    std::cout<<"Gameover!!!\n\n";
    SetTextColor(7 | FOREGROUND_INTENSITY);
    std::cout<<"Your best score: "<<GetScoreFromFile(file, file_name)<<"\n\n";
    std::cout<<"Your score: "<<score<<"\n\n";
    std::cout<<"Death cause: ";
    switch(death_cause){
        case WALL:
            std::cout<<"Wall\n\n";
            break;
        case TAIL:
            std::cout<<"Tail\n\n";
            break;
    }
    system("pause");
}

void WinScreen(int score, std::fstream &file, std::string file_name){
    CheckScore(score, file, file_name);

    system("cls");
    SetTextColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    std::cout<<"You are a pro player!!! ._.\n\n";
    SetTextColor(7 | FOREGROUND_INTENSITY);
    std::cout<<"Your best score: "<<GetScoreFromFile(file, file_name)<<"\n\n";
    std::cout<<"Your score: "<<score<<"\n\n";
    std::cout<<"Press a key to return into the menu.";

    system("pause");
}