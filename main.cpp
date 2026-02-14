#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <cstdlib>
#include <cmath>

using namespace std;

vector<vector<int>> goalState ={
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 0}
};

vector<pair<int,int>> directions ={
    {-1,0}, {1,0}, {0,-1}, {0,1}
};

struct Node {
    vector<vector<int>> state; //curr state
    int depth; //g(n)
    int heuristic; //h(n)
    int cost;

    Node(vector<vector<int>> state, int depth, int heuristic) { //constructor node taking in variables state, depth, heuristic, & cost
        this->state = state;
        this->depth = depth;
        this->heuristic = heuristic;
        this->cost = depth + heuristic;
    }

    bool operator>(const Node other) const { //overloading > to compare costs inside the pq
        return cost > other.cost;
    }
};

void printState(vector<vector<int>> state){
    cout << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++){
            cout << state[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

int misplacedTile(vector<vector<int>> state){ //calculates number of misplaced tiles compared to goal state
    int h = 0;
    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (state[i][j] != 0 && state[i][j] != goalState[i][j]){ //doesnt account for 0, state != goalstate = not correct pos
                h++;
            }
        }
    }
    return h;
}

int manhattanDistance(vector<vector<int>> state){//calculates sum of manhattan distances of each tile from its goal position
    int h = 0;
    for (int val = 1; val <= 8; val++){
        int currRow, currCol, goalRow, goalCol;
        for (int i = 0; i < 3; i++){
            for (int j = 0; j < 3; j++){
                if (state[i][j] == val){ //finds curr position of tile val in state and its goal position
                    currRow = i;
                    currCol = j;
                }
                if (goalState[i][j] == val){
                    goalRow = i;//finds curr position of tile val in state and its goal position
                    goalCol = j;
                }
            }
        }
        h += ((abs(currRow - goalRow)) + (abs(currCol - goalCol)));
    }
    return h;
}

vector<Node> expand(Node node, int QUEUEING_FUNCTION){
    vector<Node> children;
    int blankRow, blankCol;
    int h = 0;

    for (int i = 0; i < 3; i++){
        for (int j = 0; j < 3; j++){
            if (node.state[i][j] == 0){
                blankRow = i;
                blankCol = j;
            }
        }
    }

    for (auto& d : directions){
        int newRow = blankRow + d.first;
        int newCol = blankCol + d.second;

        if (newRow >= 0 && newRow < 3 && newCol >= 0 && newCol < 3){
            vector<vector<int>> newState = node.state;
            swap(newState[blankRow][blankCol], newState[newRow][newCol]); //switching blank with adjacent tile to create new state

            if (QUEUEING_FUNCTION == 2){
                h = misplacedTile(newState);
            }
            else if (QUEUEING_FUNCTION == 3){
                h = manhattanDistance(newState);
            }
            children.push_back(Node(newState, node.depth + 1, h));
        }
    }
    return children;
}

void general_search(vector<vector<int>> initialState, int QUEUEING_FUNCTION){ //main driver search, if choice != 2 || 3, then uniform
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    int nodesExpanded = 0;
    int maxQueueSize = 1;

    int initialHeuristic = 0;
    if (QUEUEING_FUNCTION == 2){
        initialHeuristic = misplacedTile(initialState);
    }
    else if (QUEUEING_FUNCTION == 3){
        initialHeuristic = manhattanDistance(initialState);
    }

    pq.push(Node(initialState, 0, initialHeuristic)); //make node of initial and push onto pq
    while (!pq.empty()) { //continues until pq empty or goal reached
        if (pq.size() > maxQueueSize){
            maxQueueSize = pq.size();
        }
        Node curr = pq.top();
        pq.pop();

        cout << "Expanding state with g(n) = " << curr.depth << " and h(n) = " << curr.heuristic << endl;
        printState(curr.state);

        if (curr.state == goalState) {
            cout << "Goal reached!" << endl;
            cout << "Nodes expanded: " << nodesExpanded << endl;
            cout << "Max queue size: " << maxQueueSize << endl;
            cout << "Depth: " << curr.depth << endl;
            return;
        }
        nodesExpanded++;
        vector<Node> children = expand(curr, QUEUEING_FUNCTION); //calls expand to get children of curr node, then pushes them into pq
        for (auto& child : children) 
            pq.push(child);
    }
    cout << "failure" << endl; //failure returned when empty
    return;
}

int main(){
    vector<vector<int>> initialState(3, vector<int>(3));
    int QUEUEING_FUNCTION;

    cout << "This is Tony Zhou's 8-puzzlesolver." << endl;
    cout << "Please enter the initial state (use 0 for blank):" << endl;

    for(int i = 0; i < 3; i++){
        cout << "Enter row " << i+1 << ": ";
        for(int j = 0; j < 3; j++){
            cin >> initialState[i][j];
        }
    }

    cout << "Choose algorithm:" << endl;
    cout << "1. Uniform Cost Search" << endl;
    cout << "2. A* with the Misplaced Tile heuristic" << endl;
    cout << "3. A* with the Manhattan Distance heuristic" << endl;

    cin >> QUEUEING_FUNCTION;

    general_search(initialState, QUEUEING_FUNCTION);
    return 0;
}
