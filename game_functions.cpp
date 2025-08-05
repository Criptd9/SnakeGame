#include <iostream>
#include "headers/game_functions.h"

void DrawMap(const int ROW, const int COL){
    system("cls");
    for(int i=0;i<COL;i++){
        for(int j=0;j<ROW;j++){
            if(i == 0 || i == COL - 1){
                SetTextColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
                std::cout<<"#";
            }
            else{
                if(j == 0 || j == ROW - 1){
                    SetTextColor(FOREGROUND_BLUE | FOREGROUND_INTENSITY);
                    std::cout<<"#";
                }
                else{
                    std::cout<<" ";
                }
            }
        }
        std::cout<<"\n";
    }
}

void init_function(int &score, Snake &snake, Apple &apple, const int ROW, const int COL){
    DrawMap(ROW, COL);

    score = 0;

    snake.x = 20;
    snake.y = 10;
    snake.dir = snake.STOP;

    apple = Init_Apple(apple, ROW, COL);
}

void DrawFunction(bool run, std::vector<EmptySpace*>&empty_space_vector, Apple apple, std::vector<Tail*>tail_vector, Snake snake, int score, const int ROW, const int COL){
    if(run){
        for(EmptySpace* t_empty_space : empty_space_vector){
            gotoxy(t_empty_space->x, t_empty_space->y);
            std::cout<<t_empty_space->c_empty_space;
        }

        empty_space_vector = EraseEmptySpaces(empty_space_vector);

        gotoxy(apple.x, apple.y);
        SetTextColor(apple.color | FOREGROUND_INTENSITY);
        std::cout<<apple.c_apple;

        if(tail_vector.size() > 0){
            for(int i=0;i<tail_vector.size();i++){
                gotoxy(tail_vector[i]->x, tail_vector[i]->y);
                SetTextColor(tail_vector[i]->color | FOREGROUND_INTENSITY);
                std::cout<<tail_vector[i]->c_tail;
            }
        }

        gotoxy(snake.x, snake.y);
        SetTextColor(snake.color | FOREGROUND_INTENSITY);
        std::cout<<snake.head;

        SetTextColor(7 | FOREGROUND_INTENSITY); //Set the text to gray

        gotoxy(0, COL + 2); //Clear old score
        std::cout<<"          ";

        gotoxy(0, COL + 2);
        std::cout<<"Score: "<<score;

        gotoxy(ROW, COL + 6);
        std::cout<<"Made by: Salvatore Balestriere";

        gotoxy(0, COL + 4);
        std::cout<<"Use the arrows to move";
        
        gotoxy(0, COL + 6);
        std::cout<<"Press 'e' to exit";
    }
}

int GetScoreFromFile(std::fstream &file, const std::string file_name){
    int score;

    std::string s_score;
    char chr;

    file.open(file_name, std::fstream::in | std::fstream::out | std::fstream::app);

    if(file.is_open()){
        while(file.get(chr)){
            s_score += chr;
        }
    }
    else{
        throw std::runtime_error("Failed to open the file " + file_name);
    }

    file.close();

    if(s_score == ""){
        score = 0;
    }
    else{
        score = stoi(s_score);
    }

    return score;
}

void SetNewScore(std::fstream &file, int new_score, std::string file_name){
    file.open(file_name, std::fstream::in | std::fstream::out | std::fstream::trunc);

    if(file.is_open()){
        file<<std::to_string(new_score);
    }
    else{
        throw std::runtime_error("Failed to open the file " + file_name);
    }

    file.close();
}

void CheckScore(int new_score, std::fstream &file, std::string file_name){
    int current_score = GetScoreFromFile(file, file_name);

    if(new_score > current_score){
        SetNewScore(file, new_score, file_name);
    }
}