#include "utils.h"
#include <iostream>
using std::vector, std::string, std::cout;

//utils
void display(const vector<float> &displayVector, string name){
    cout << name << ":\n";
    for(auto &x : displayVector){
        cout << x << " ";
    }
    cout << "\n";
}

void display(const vector<vector<float>> &displayVector, string name){
    cout << name << ":\n";
    for(auto &cur_vector : displayVector){
        for(auto &x : cur_vector){
            cout << x << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

void display(const vector<vector<vector<float>>> &displayVector, string name){
    cout << name << ":\n";
    for(auto &cur_2Dvector : displayVector){
        for(auto &cur_vector : cur_2Dvector){
            for(auto &x : cur_vector){
                cout << x << " ";
            }
            cout << "\n";
        }
        cout << "\n";
    }
    cout << "\n";
}