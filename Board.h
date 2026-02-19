#include <iostream>
#include <climits>
#include <vector>
#include <utility>
#include <queue>


using namespace std;

class Char {
 public:
    // data
    char character;
    // traversal tools
    int travelCost;
    bool visited = false;
    pair<int, int> position;
    pair<int, int> previous;

    Char(const char& ch = 'x') {
        character = ch;
        travelCost = INT_MAX;
    }
};

class compareChars {
 public:
    bool operator()(const Char* a, const Char* b) {
        if(a->travelCost > b->travelCost) {
            return true;
        }
        return false;
    }
};

class Board {
 private:

    /*board
    0 -> 0 1 2 3 4
    1 -> 0 1 2 3 4
    2 -> 0 1 2 3 4
    3 -> 0 1 2 3 4
    first column = vector<vector>
    each row is a vector<Char>*/

    vector<vector<Char*>> board;
    pair<int, int> start = {1,1};
    pair<int, int> end;

    void print() const {
        for(vector<Char*> i : board) {
            for(Char* j : i) {
                cout << j->character << " ";
            }
            cout << endl;
        }
    }

    vector<pair<int, int>> shortestPathFinder() {
        vector<pair<int, int>> shortestPath;
        priority_queue<Char*, vector<Char*>, compareChars> minQ;
        vector<Char*> neighbors(4);
        Char* neighbor = nullptr;
        bool done = false;
        // step 1 - visit start/F
        Char* ch = board[start.second][start.first];
        ch->travelCost = 0;
        minQ.push(ch);

        while(minQ.empty() == false) {
            ch = minQ.top();
            minQ.pop();

            if(ch->visited != true) {

                if(ch->character == '%') { // if path = found
                    done = true;
                    break;
                }
                else {
                    // left neighbor
                    neighbor = board[ch->position.second][ch->position.first - 1];
                    neighbors[0] = neighbor;
                    // right neighbor
                    neighbor = board[ch->position.second][ch->position.first + 1];
                    neighbors[1] = neighbor;
                    // up neighbor
                    neighbor = board[ch->position.second - 1][ch->position.first];
                    neighbors[2] = neighbor;
                    // down neighbor
                    neighbor = board[ch->position.second + 1][ch->position.first];
                    neighbors[3] = neighbor;

                    for(Char* i : neighbors) {
                        if(i->character == ' ' || i->character == '%') {
                            if(ch->travelCost + 1 < i->travelCost) {
                                i->travelCost = ch->travelCost + 1;
                                i->previous.first = ch->position.first;
                                i->previous.second = ch->position.second;

                                if(i->visited == false) {
                                    minQ.push(i);
                                }
                            }
                        }
                        else if(i->character == 'Y') {
                            if(ch->travelCost + 4 < i->travelCost) {
                                i->travelCost = ch->travelCost + 4;
                                i->previous.first = ch->position.first;
                                i->previous.second = ch->position.second;
                                
                                if(i->visited == false) {
                                    minQ.push(i);
                                }
                            }
                        }
                    }
                    ch->visited = true;
                }
            }
        }

        if(done == true) {
            ch = board[end.second][end.first];
            shortestPath.push_back(end);
            while(ch->previous.first != -1) {
                shortestPath.push_back(ch->previous);
                ch = board[ch->previous.second][ch->previous.first];
            }
        }
        else {
            cout << "Path to snack not found";
        }
    
        return shortestPath;
    }

 public:

    Board(const vector<vector<char>>& inputBoard) {
        Char* ch = nullptr;

        // match board width to inputBoard
        this->board.resize(inputBoard.size());

        // add each char in inputBoard as a Char in our board
        for(int i = 0; i < inputBoard.size(); i++) {
            for(int j = 0; j < inputBoard[i].size(); j++) {
                // add to custom Char board
                ch = new Char(inputBoard[i][j]);
                this->board[i].push_back(ch);

                // set start or end and position
                if(ch->character == 'F') {
                    start.first = j;
                    start.second = i;
                    ch->previous.first = -1;
                    ch->previous.second = -1;
                }
                else if(ch->character == '%') {
                    end.first = j;
                    end.second = i;
                }
                ch->position.first = j;
                ch->position.second = i;
            }
        } 
    }

    ~Board() {
        for(vector<Char*> i : board) {
            for(Char* j : i) {
                delete j;
            }
        }
    }

    vector<pair<int, int>> findShortestPath() {
        // print board by itself
        cout << "Finding shortest path from fish (F) to snack (%) using the following board:\n";
        print();
        cout << endl;

        // find shortest path
        vector<pair<int, int>> shortestPath = shortestPathFinder();

        // print board with shortest path marked
        if(shortestPath.size() != 0) {
        cout << "Printing shortest path from fish (F) to snack (%):\n";
        for(int i = shortestPath.size() - 2; i >= 1; i--) {
            board[shortestPath[i].second][shortestPath[i].first]->character = '.';
        }
        print();
        cout << "Total cost of path: " << board[end.second][end.first]->travelCost << endl;
        }
        return shortestPath;
    }
};