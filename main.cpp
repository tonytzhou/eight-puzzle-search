#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>

using namespace std;

vector<vector<int>> goalState = { //goal state that we want to reach
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 0}
};


void uniformCostSearch(vector<vector<int>>& graph){
}

void aStarMisplaced(vector<vector<int>>& graph){
}

void aStarManhattan(vector<vector<int>>& graph){
}

void generalSearch(vector<vector<int>>& graph, int function){
    if(function == 1){
        uniformCostSearch(graph);
    }
    else if(function == 2){
        aStarMisplaced(graph);
    }
    else if(function == 3){
        aStarManhattan(graph);
    }
    else{
        cout << "Invalid function choice." << endl;
    }
}

int main(){
    vector<vector<int>> initialState(3, vector<int>(3));
    cout << "This is Tony Zhou's 8-puzzle solver." << endl << 
            "Please enter the initial state of the puzzle (use 0 for the blank tile): " << endl;
    for(int i = 0; i < 3; i++){
        cout << "Please enter row " << i + 1 << " (3 numbers separated by spaces): ";
        for(int j = 0; j < 3; j++){
            cin >> initialState[i][j]; //enter 3
        }
    }
    cout << "Please choose the search algorithm to solve the puzzle: " << endl;

}

