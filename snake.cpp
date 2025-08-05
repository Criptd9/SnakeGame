#include <iostream>
#include "headers/snake.h"
#include "headers/ui.h"

std::vector<Tail*> EraseTail(std::vector<Tail*> tail_vector){
    if(tail_vector.size() > 0){
        for(int i=static_cast<int>(tail_vector.size()-1);i>=0;i--){
            delete tail_vector[i];
            tail_vector.erase(tail_vector.begin() + i);
        }
    }

    tail_vector.clear();

    return tail_vector;
}

void ChangeDir(std::atomic<int>&dir, bool &run){
    if(_kbhit()){
        char key = _getch();

        switch(key){
            case ARROW_UP_KEY:
                dir = Snake::UP;
                break;
            case ARROW_DOWN_KEY:
                dir = Snake::DOWN;
                break;
            case ARROW_LEFT_KEY:
                dir = Snake::LEFT;
                break;
            case ARROW_RIGHT_KEY:
                dir = Snake::RIGHT;
                break;
            case 'e':
                run = false;
                break;
            case 'E':
                run = false;
                break;
        }
    }
}

std::vector<EmptySpace*> GenerateEmptySpace_Snake(std::vector<EmptySpace*>empty_space_vector, Snake snake){
    EmptySpace* empty_space = new EmptySpace;

    empty_space->x = snake.x;
    empty_space->y = snake.y;

    empty_space_vector.push_back(empty_space);

    return empty_space_vector;
}

std::vector<EmptySpace*> GenerateEmptySpace_Tail(std::vector<Tail*>tail_vector, std::vector<EmptySpace*>empty_space_vector, int index){
    EmptySpace* empty_space = new EmptySpace;

    empty_space->x = tail_vector[index]->x;
    empty_space->y = tail_vector[index]->y;

    empty_space_vector.push_back(empty_space);

    return empty_space_vector;
}

std::vector<Tail*> MoveTail(std::vector<Tail*> tail_vector, std::vector<EmptySpace*>&empty_space_vector, Snake snake){
    if(tail_vector.size() > 0){
        for(int i=static_cast<int>(tail_vector.size()-1);i>=0;i--){
            if(i == tail_vector.size()-1){
                empty_space_vector = GenerateEmptySpace_Tail(tail_vector, empty_space_vector, i);
            }
            if(i > 0){
                tail_vector[i]->x = tail_vector[i-1]->x;
                tail_vector[i]->y = tail_vector[i-1]->y;
            }
            else{
                tail_vector[i]->x = snake.x;
                tail_vector[i]->y = snake.y; 
            }
        }
    }

    return tail_vector;
}

void OppositeCheck(std::atomic<int>&next_dir, Snake &snake){
    int opposite_check = snake.dir + next_dir;

    if(opposite_check != 0){
        snake.dir = static_cast<Snake::Direction>(next_dir.load());
    }
}

void MoveSnake(Snake &snake){
    switch(snake.dir){
        case snake.UP:
            snake.y--;
            break;
        case snake.DOWN:
            snake.y++;
            break;
        case snake.LEFT:
            snake.x--;
            break;
        case snake.RIGHT:
            snake.x++;
            break;
    }
}

void CheckWallCollision(int score, bool &run, Snake snake, const int ROW, const int COL, std::fstream &file, std::string file_name){
    if(snake.x == ROW - 1 || snake.x == 0 || snake.y == COL - 1 || snake.y == 0){
        run = false;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        GameOverScreen(WALL, score, file, file_name);
    }
}

void CheckTailCollision(std::vector<Tail*> tail_vector, int score, bool &run, Snake snake, std::fstream &file, std::string file_name){
    if(tail_vector.size() > 0){
        for(int i=0;i<tail_vector.size();i++){
            if(snake.x == tail_vector[i]->x && snake.y == tail_vector[i]->y){
                run = false;
                std::this_thread::sleep_for(std::chrono::seconds(1));
                GameOverScreen(TAIL, score, file, file_name);
            }
        }
    }
}

std::vector<Tail*> IncreaseTail(std::vector<Tail*> tail_vector,int &score, Snake snake){
    Tail* tail = new Tail;

    tail->x = snake.x;
    tail->y = snake.y;

    score++;

    tail_vector.push_back(tail);

    return tail_vector;
}