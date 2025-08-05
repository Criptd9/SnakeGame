#include <iostream>
#include "headers/empty_space.h"

std::vector<EmptySpace*> EraseEmptySpaces(std::vector<EmptySpace*>empty_space_vector){
    if(empty_space_vector.size() > 0){
        for(int i=static_cast<int>(empty_space_vector.size()-1);i>=0;i--){
            delete empty_space_vector[i];
            empty_space_vector.erase(empty_space_vector.begin() + i);
        }
    }

    empty_space_vector.clear();

    return empty_space_vector;
}