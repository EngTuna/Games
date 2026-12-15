#ifndef MISERE_GAME_H
#define MISERE_GAME_H

#include <iostream>
#include <vector>

using namespace std;

class MisereBoard {
private:
    vector<vector<char>> grid;
    char emptyCell;
    int movesCount;

    // دالة مساعدة تتحقق هل اللاعب ده عمل تلاتة ورا بعض ولا لأ
    bool hasThreeInRow(char sym) const {
        // فحص الصفوف
        for (int r = 0; r < 3; r++) {
            if (grid[r][0] == sym && grid[r][1] == sym && grid[r][2] == sym) {
                return true;
            }
        }
        // فحص الأعمدة
        for (int c = 0; c < 3; c++) {
            if (grid[0][c] == sym && grid[1][c] == sym && grid[2][c] == sym) {
                return true;
            }
        }
        // فحص القطرين
        if (grid[0][0] == sym && grid[1][1] == sym && grid[2][2] == sym) {
            return true;
        }
        if (grid[0][2] == sym && grid[1][1] == sym && grid[2][0] == sym) {
            return true;
        }
        return false;
    }

public:
    MisereBoard(char blank = '.') : emptyCell(blank), movesCount(0) {
        grid = vector<vector<char>>(3, vector<char>(3, emptyCell));
    }

    // وضع علامة في خلية فارغة (إرجاع true لو الحركة صحيحة)
    bool placeMark(int r, int c, char sym) {
        if (r < 0 || r >= 3 || c < 0 || c >= 3) return false;
        if (grid[r][c] != emptyCell) return false;

        grid[r][c] = sym;
        movesCount++;
        return true;
    }

    // في Misère: عمل تلاتة ورا بعض يعني خسارة لهذا اللاعب
    bool isLose(char sym) const {
        return hasThreeInRow(sym);
    }

    // تعادل لو الشبكة اتملت (9 حركات) ومحدش خسر بعمل تلاتة ورا بعض
    bool isDraw() const {
        if (movesCount < 9) return false;
        return !hasThreeInRow('X') && !hasThreeInRow('O');
    }

    void display() const {
        cout << "\n  0 1 2\n";
        for (int r = 0; r < 3; r++) {
            cout << r << " ";
            for (int c = 0; c < 3; c++) {
                cout << grid[r][c] << " ";
            }
            cout << "\n";
        }
    }
};

#endif