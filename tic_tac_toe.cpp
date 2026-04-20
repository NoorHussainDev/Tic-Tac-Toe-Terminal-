#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

char player = 'X';
char matrix[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };

// دالة لمسح الشاشة تعمل على مختلف الأنظمة
void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void draw() {
    clearScreen();
    cout << "\n\t--- Tic-Tac-Toe: A Game of Decisions ---\n\n";
    for (int r = 0; r < 3; r++) {
        cout << "\t\t  ";
        for (int c = 0; c < 3; c++) {
            cout << matrix[r][c];
            if (c < 2) cout << "  |  ";
        }
        if (r < 2) cout << "\n\t\t---------------\n";
    }
    cout << "\n\t----------------------------------------\n";
}

void replace() {
    char pos;
    cout << "\n\tPlayer (" << player << "), choose your path: ";
    cin >> pos;
    bool found = false;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (matrix[r][c] == pos) {
                matrix[r][c] = player;
                found = true;
            }
        }
    }
    if (found) {
        player = (player == 'X') ? 'O' : 'X';
    } else {
        cout << "\tInvalid move. Even in life, some paths are already taken.\n";
        // تأخير لمدة 800 مللي ثانية
        std::this_thread::sleep_for(std::chrono::milliseconds(800));
    }
}

char check() {
    // التحقق من الصفوف والأعمدة
    for (int i = 0; i < 3; i++) {
        if (matrix[i][0] == matrix[i][1] && matrix[i][1] == matrix[i][2]) return matrix[i][0];
        if (matrix[0][i] == matrix[1][i] && matrix[1][i] == matrix[2][i]) return matrix[0][i];
    }
    // التحقق من الأقطار
    if (matrix[0][0] == matrix[1][1] && matrix[1][1] == matrix[2][2]) return matrix[0][0];
    if (matrix[0][2] == matrix[1][1] && matrix[1][1] == matrix[2][0]) return matrix[0][2];

    // التحقق إذا كانت اللعبة مستمرة أو تعادل
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++)
            if (matrix[r][c] != 'X' && matrix[r][c] != 'O') return 'C'; 
            
    return 'D'; // تعادل
}

int main() {
    // إعداد اللون (يعمل على ويندوز)
    #ifdef _WIN32
        system("color 0F");
    #endif

    while (true) {
        draw();
        replace();
        char res = check();
        if (res != 'C') {
            draw();
            if (res == 'D') {
                cout << "\n\t[ Draw ]\n\t\"A peaceful balance. No winners, no losers.\"" << endl;
                cout << "\t\"Like life, when we share the space, we find harmony.\"" << endl;
            } else {
                cout << "\n\t[ Winner: " << res << " ]\n\t\"Victory is sweet, but the journey was the true prize.\"" << endl;
                cout << "\t\"Your past moves don't define you, but your final goal does.\"" << endl;
            }
            cout << "\n\t\"Always remember: You are free from the judgments of the past.\"" << endl;
            break;
        }
    }
    return 0;
}
