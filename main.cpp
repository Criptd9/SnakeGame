#include "headers/game_functions.h"
#include "headers/ui.h"

#define GAME_RATE 80 //Milliseconds

#define ROW 40
#define COL 20

using namespace std;

fstream best_score_file;
const string file_name = "BestScore.txt";

int score;

Snake snake;

vector<Tail*> tail_vector;

atomic<int> next_direction(snake.STOP);

Apple apple;

vector<EmptySpace*>empty_space_vector;

void Input_function(bool &run){
    while(run){
        ChangeDir(next_direction, run);

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
}

void Update(bool &run){
    empty_space_vector = GenerateEmptySpace_Snake(empty_space_vector, snake);

    tail_vector = MoveTail(tail_vector, empty_space_vector, snake);

    OppositeCheck(next_direction, snake);

    MoveSnake(snake);

    if(score == TAIL_SIZE){
        run = true;

        this_thread::sleep_for(std::chrono::seconds(1));

        WinScreen(score, best_score_file, file_name);
    }
    else{
        CheckWallCollision(score, run, snake, ROW, COL, best_score_file, file_name);

        CheckTailCollision(tail_vector, score, run , snake, best_score_file, file_name);
    }

    if(run){
        if(snake.x == apple.x && snake.y == apple.y){
            tail_vector = IncreaseTail(tail_vector, score , snake);

            empty_space_vector = GenerateEmptySpace_Apple(empty_space_vector, apple);
            
            apple = Init_Apple(apple, ROW, COL);
        }
    }

    this_thread::sleep_for(std::chrono::milliseconds(GAME_RATE));
}

int main(){
    srand(static_cast<unsigned int>(time(NULL))); //New seed
    HideConsoleCursor();

    bool run = true;

    thread inputThread(Input_function, std::ref(run));

    init_function(score, snake, apple, ROW, COL);

    while(run){
        Update(run);
        DrawFunction(run, empty_space_vector, apple, tail_vector, snake, score, ROW, COL);
    }

    inputThread.join();

    empty_space_vector = EraseEmptySpaces(empty_space_vector);
    tail_vector = EraseTail(tail_vector);

    return 0;
}