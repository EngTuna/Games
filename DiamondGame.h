#ifndef DIAMOND_GAME_H
#define DIAMOND_GAME_H

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct LineInfo {
    int length;
    int direction; // 0: أفقي، 1: رأسي، 2: قطر رئيسي، 3: قطر فرعي
};

class DiamondBoard {
private:
    static const int SIZE = 5;
    vector<vector<char>> grid;
    char emptyCell;
    char blockedCell;
    int validCellsCount;
    int movesCount;

    // التحقق أن الخلية داخل شكل المعين (مسافة مانهاتن من المركز (2,2) <= 2)
    bool isInsideDiamond(int r, int c) const {
        if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) return false;
        return (abs(r - 2) + abs(c - 2)) <= 2;
    }

    // إيجاد كل الخطوط المتصلة (طولها >= 3) لنفس الرمز في اتجاه محدد
    void collectLinesInDirection(char sym, int dr, int dc, int dirId, vector<LineInfo>& lines) const {
        for (int r = 0; r < SIZE; r++) {
            for (int c = 0; c < SIZE; c++) {
                if (!isInsideDiamond(r, c) || grid[r][c] != sym) continue;

                // نتأكد إن دي بداية سلسلة في هذا الاتجاه حتى لا نعد الجزء نفسه مرتين
                int prevR = r - dr;
                int prevC = c - dc;
                if (isInsideDiamond(prevR, prevC) && grid[prevR][prevC] == sym) {
                    continue;
                }

                int len = 0;
                int curR = r, curC = c;
                while (isInsideDiamond(curR, curC) && grid[curR][curC] == sym) {
                    len++;
                    curR += dr;
                    curC += dc;
                }

                if (len >= 3) {
                    lines.push_back({len, dirId});
                }
            }
        }
    }

public:
    DiamondBoard(char blank = '.', char blocked = '#')
        : emptyCell(blank), blockedCell(blocked), validCellsCount(0), movesCount(0) {
        grid = vector<vector<char>>(SIZE, vector<char>(SIZE, blockedCell));
        for (int r = 0; r < SIZE; r++) {
            for (int c = 0; c < SIZE; c++) {
                if (isInsideDiamond(r, c)) {
                    grid[r][c] = emptyCell;
                    validCellsCount++;
                }
            }
        }
    }

    bool placeMark(int r, int c, char sym) {
        if (!isInsideDiamond(r, c)) return false;
        if (grid[r][c] != emptyCell) return false;

        grid[r][c] = sym;
        movesCount++;
        return true;
    }

    // الفوز: وجود خط طوله 3 على الأقل وخط طوله 4 على الأقل في اتجاهين مختلفين
    bool isWin(char sym) const {
        vector<LineInfo> lines;
        collectLinesInDirection(sym, 0, 1, 0, lines);  // أفقي
        collectLinesInDirection(sym, 1, 0, 1, lines);  // رأسي
        collectLinesInDirection(sym, 1, 1, 2, lines);  // قطر رئيسي
        collectLinesInDirection(sym, 1, -1, 3, lines); // قطر فرعي

        for (size_t i = 0; i < lines.size(); i++) {
            for (size_t j = 0; j < lines.size(); j++) {
                if (i == j) continue;
                if (lines[i].direction == lines[j].direction) continue;

                // خط بطول 3 وخط بطول 4 في اتجاهين مختلفين
                if ((lines[i].length >= 3 && lines[j].length >= 4) ||
                    (lines[i].length >= 4 && lines[j].length >= 3)) {
                    return true;
                }
            }
        }
        return false;
    }

    bool isDraw() const {
        return (movesCount == validCellsCount) && !isWin('X') && !isWin('O');
    }

    void display() const {
        cout << "\n    0 1 2 3 4\n";
        for (int r = 0; r < SIZE; r++) {
            cout << "  " << r << " ";
            for (int c = 0; c < SIZE; c++) {
                cout << grid[r][c] << " ";
            }
            cout << "\n";
        }
    }
};

#endif