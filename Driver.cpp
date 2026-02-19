#include "Board.h"

bool test1(Board& board) {
    cout << "** Test 1: testing board creation and shortest path **\n"
            "** finding functionality using a small test board **\n\n";

    bool result = true;
    vector<pair<int, int>> path = board.findShortestPath();
    vector<pair<int, int>> expectedPath = {make_pair(5, 4), make_pair(5, 3), 
    make_pair(5, 2), make_pair(4, 2), make_pair(3, 2), make_pair(3, 1),
    make_pair(2, 1), make_pair(1, 1)};

    if(path.size() == expectedPath.size()) {
        for(int i = 0; i < path.size(); i++) {
            if(path[i] != expectedPath[i]) {
                result = false;
                break;
            }
        }
        return result;
    }
    return false;
}

bool test2(Board& board) {
    cout << "** Test 2: testing board creation and shortest path **\n"
            "** finding functionality using a small test board **\n"
            "** a path should not be findable **\n\n";

    vector<pair<int, int>> path = board.findShortestPath();
    if(path.size() == 0) {
        return true;
    }
    return false;
}

bool test3(Board& board) {
    cout << "** Test 3: testing board creation and shortest path **\n"
            "** finding functionality using a larger board from canvas **\n\n";

    bool result = true;
    vector<pair<int, int>> path = board.findShortestPath();
    vector<pair<int, int>> expectedPath = {make_pair(22, 10), make_pair(22, 11), make_pair(22, 12),
    make_pair(23, 12), make_pair(24, 12), make_pair(25, 12), make_pair(26, 12), make_pair(26, 11),
    make_pair(26, 10), make_pair(26, 9), make_pair(26, 8), make_pair(25, 8), make_pair(24, 8),
    make_pair(23, 8), make_pair(22, 8), make_pair(21, 8), make_pair(20, 8), make_pair(19, 8),
    make_pair(19, 9), make_pair(19, 10), make_pair(18, 10), make_pair(17, 10), make_pair(16, 10), 
    make_pair(15, 10), make_pair(14, 10), make_pair(13, 10), make_pair(12, 10), make_pair(12, 9),
    make_pair(11, 9), make_pair(10, 9), make_pair(9, 9), make_pair(8, 9), make_pair(7, 9),
    make_pair(6, 9), make_pair(5, 9), make_pair(4, 9), make_pair(3, 9), make_pair(2, 9), make_pair(1, 9), 
    make_pair(1, 8), make_pair(1, 7), make_pair(1, 6), make_pair(1, 5), make_pair(1, 4), make_pair(1, 3),
    make_pair(1, 2), make_pair(1, 1)};

    if(path.size() == expectedPath.size()) {
        for(int i = 0; i < path.size(); i++) {
            if(path[i] != expectedPath[i]) {
                result = false;
                break;
            }
        }
        return result;
    }
    return false;
}

int main() {
    // test board
    string row1 = "#########";
    string row2 = "#F  ### #";
    string row3 = "#   YYY #";
    string row4 = "### #   #";
    string row5 = "#   #%###";
    string row6 = "#   YY  #";
    string row7 = "#       #";
    string row8 = "#########";

    vector<string> testRows = {row1, row2, row3, row4, row5, row6, row7, row8};
    vector<vector<char>> testBoard(8);
    
    for(int i = 0; i < testRows.size(); i++) {
        for(char ch : testRows[i]) {
            testBoard[i].push_back(ch);
        }
    }
    Board testBoard1(testBoard);
    bool result1 = test1(testBoard1);

    if(result1 == true) {
        cout << "\nTest sucess - Shortest path is correct\n\n";
    }
    else {
        cout << "\nTest failure - Shortest path is incorrect\n\n";
    }

    // test board with no possible path to snack
    row1 = "######";
    row2 = "#F  ##";
    row3 = "#   Y#";
    row4 = "### ##";
    row5 = "#%# ##";
    row6 = "######";

    vector<string> test2Rows = {row1, row2, row3, row4, row5, row6};
    vector<vector<char>> testBoard2(6);
    
    for(int i = 0; i < test2Rows.size(); i++) {
        for(char ch : test2Rows[i]) {
            testBoard2[i].push_back(ch);
        }
    }
    Board board2(testBoard2);
    bool result2 = test2(board2);

    if(result2 == true) {
        cout << "\nTest sucess - Path not possible\n\n";
    }
    else {
        cout << "\nTest failure\n\n";
    }

    // canvas board
    row1 = "###############################";
    row2 = "#F    YYYY      ##  ##  ###   #";
    row3 = "# ##  ####   #####  ##  ##    #";
    row4 = "# ##  ####   #####            #";
    row5 = "# ##  ####   #####  ###  #### #";
    row6 = "#        YYYY       ###  #### #";
    row7 = "# #######YYYY#####  ###YY#### #";
    row8 = "# #######YYYY#####  ###YY#### #";
    string row9 = "# ##         #####     YY     #";
    string row10 = "#            #####  ######    #";
    string row11 = "# ####              ##% ##    #";
    string row12 = "# ####YYY###  ####  ##  ##  ###";
    string row13 = "#     YYY###        ##        #";
    string row14 = "###############################";
    vector<string> rows = {row1, row2, row3, row4, row5, row6, row7, row8, row9, row10, row11, row12, row13, row14};
    vector<vector<char>> gameBoard(14);
    
    for(int i = 0; i < rows.size(); i++) {
        for(char ch : rows[i]) {
            gameBoard[i].push_back(ch);
        }
    }

    Board gameBoard1(gameBoard);
    bool result3 = test3(gameBoard1);

    if(result3 == true) {
        cout << "\nTest sucess - Shortest path is correct\n\n";
    }
    else {
        cout << "\nTest failure - Shortest path is incorrect\n\n";
    }
}