#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <map>
#include <algorithm>

using namespace std;

typedef vector<int> Board;
Board goal = {1, 2, 3, 4, 5, 6, 7, 8, 0};

void print(Board board)
{   
    for(int boardIndex = 0; boardIndex < 9; boardIndex++) 
    {
        if(board[boardIndex] == 0) 
        {
            cout << "_ ";
        }
        else
        {
            cout << board[boardIndex] << " ";
        }

        if((boardIndex + 1) % 3 == 0) 
        {
            cout << endl;
        }
    }

    cout << "-----------" << endl;
}

void solveDFS(Board start, int limit)
{
    stack<Board> stack;

    map<Board, Board> parent;
    map<Board, string> moveDone;
    map<Board, int> depth;

    stack.push(start);
    parent[start] = start;
    depth[start] = 0;

    while(!stack.empty())
    {
        Board currentBoard = stack.top();
        stack.pop();

        if(currentBoard == goal)
        {
            cout << "Goal reached!" << endl;

            vector<Board> path;
            Board temporaryBoard = currentBoard;

            while(temporaryBoard != start)
            {
                path.push_back(temporaryBoard);
                temporaryBoard = parent[temporaryBoard];
            }
            reverse(path.begin(), path.end());

            cout << "Step 0: START" << endl;
            print(start);

            for(int i = 0; i < path.size(); i++)
            {
                cout << "Step " << i+1 << ": " << moveDone[path[i]] << endl;
                print(path[i]);
            }

            return;
        }

        if(depth[currentBoard] >= limit) 
        {
            continue;
        }

        int zeroPosition = 0;

        for(int currentBoardIndex = 0; currentBoardIndex < 9; currentBoardIndex++) 
        {
            if(currentBoard[currentBoardIndex] == 0) 
            {
                zeroPosition = currentBoardIndex;
            }
        }

        int row = zeroPosition / 3;
        int column = zeroPosition % 3;

        if(row > 0)
        {
            Board next = currentBoard;
            swap(next[zeroPosition], next[zeroPosition - 3]);

            if(parent.find(next) == parent.end()) 
            {
                parent[next] = currentBoard;
                moveDone[next] = "UP";
                depth[next] = depth[currentBoard] + 1;
                stack.push(next);
            }
        }

        if(row < 2)
        {
            Board next = currentBoard;
            swap(next[zeroPosition], next[zeroPosition + 3]);

            if(parent.find(next) == parent.end()) 
            {
                parent[next] = currentBoard;
                moveDone[next] = "DOWN";
                depth[next] = depth[currentBoard] + 1;
                stack.push(next);
            }
        }

        if(column > 0)
        {
            Board next = currentBoard;
            swap(next[zeroPosition], next[zeroPosition - 1]);

            if(parent.find(next) == parent.end()) 
            {
                parent[next] = currentBoard;
                moveDone[next] = "LEFT";
                depth[next] = depth[currentBoard] + 1;
                stack.push(next);
            }
        }

        if(column < 2)
        {
            Board next = currentBoard;
            swap(next[zeroPosition], next[zeroPosition + 1]);

            if(parent.find(next) == parent.end()) 
            {
                parent[next] = currentBoard;
                moveDone[next] = "RIGHT";
                depth[next] = depth[currentBoard] + 1;
                stack.push(next);
            }
        }
    }

    cout << "No solution found." << endl;
}

int main() 
{
    Board start = {8, 3, 2, 5, 6, 4, 7, 1, 0};
    
    solveDFS(start, 40);
    return 0;
}