#include <iostream>
#include <cstring>
using namespace std;

const int SIZE = 8;
int arr[SIZE][SIZE];

bool isRowFilled(int row) {
    for (int j = 0; j < SIZE; j++) {
        if (arr[row][j] == 0) return false;
    }
    return true;
}

bool isColumnFilled(int col) {
    for (int i = 0; i < SIZE; i++) {
        if (arr[i][col] == 0) return false;
    }
    return true;
}

int calculateScore() {
    int k = 0;
    for (int i = 0; i < SIZE; i++) {
        if (isRowFilled(i)) k++;
        if (isColumnFilled(i)) k++;
    }
    if (k == 1) return 15;
    return (10 * k + 5 * k * k);
}

bool placePiece(int x, int y, char shape, bool rotated) {
    if (shape == 'O') {
        if (x < SIZE - 1 && y < SIZE - 1 && arr[x][y] == 0 && arr[x][y + 1] == 0 && arr[x + 1][y] == 0 && arr[x + 1][y + 1] == 0) {
            arr[x][y] = arr[x][y + 1] = arr[x + 1][y] = arr[x + 1][y + 1] = 1;
            return true;
        }
    } else if (shape == 'I') {
        if (!rotated) {
            if (x < SIZE - 3 && arr[x][y] == 0 && arr[x + 1][y] == 0 && arr[x + 2][y] == 0 && arr[x + 3][y] == 0) {
                arr[x][y] = arr[x + 1][y] = arr[x + 2][y] = arr[x + 3][y] = 1;
                return true;
            }
        } else {
            if (y < SIZE - 3 && arr[x][y] == 0 && arr[x][y + 1] == 0 && arr[x][y + 2] == 0 && arr[x][y + 3] == 0) {
                arr[x][y] = arr[x][y + 1] = arr[x][y + 2] = arr[x][y + 3] = 1;
                return true;
            }
        }
    } else if (shape == 'S') {
        if (!rotated) {
            if (x < SIZE - 1 && y < SIZE - 2 && arr[x][y + 1] == 0 && arr[x][y + 2] == 0 && arr[x + 1][y] == 0 && arr[x + 1][y + 1] == 0) {
                arr[x][y + 1] = arr[x][y + 2] = arr[x + 1][y] = arr[x + 1][y + 1] = 1;
                return true;
            }
        } else {
            if (x < SIZE - 2 && y < SIZE - 1 && arr[x][y] == 0 && arr[x + 1][y] == 0 && arr[x + 1][y + 1] == 0 && arr[x + 2][y + 1] == 0) {
                arr[x][y] = arr[x + 1][y] = arr[x + 1][y + 1] = arr[x + 2][y + 1] = 1;
                return true;
            }
        }
    } else if (shape == 'Z') {
        if (!rotated) {
            if (x < SIZE - 1 && y < SIZE - 2 && arr[x][y] == 0 && arr[x][y + 1] == 0 && arr[x + 1][y + 1] == 0 && arr[x + 1][y + 2] == 0) {
                arr[x][y] = arr[x][y + 1] = arr[x + 1][y + 1] = arr[x + 1][y + 2] = 1;
                return true;
            }
        } else {
            if (x < SIZE - 2 && y < SIZE - 1 && arr[x][y + 1] == 0 && arr[x + 1][y] == 0 && arr[x + 1][y + 1] == 0 && arr[x + 2][y] == 0) {
                arr[x][y + 1] = arr[x + 1][y] = arr[x + 1][y + 1] = arr[x + 2][y] = 1;
                return true;
            }
        }
    }
    return false;
}

int main() {
    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            char c;
            cin >> c;
            arr[x][y] = c - '0';
        }
    }

    string input;
    cin >> input;
    char piece = input[0];

    int bestX = -1, bestY = -1, maxScore = -1;
    bool bestRotated = false;

    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            int temp[SIZE][SIZE];
            memcpy(temp, arr, sizeof(arr));

            for (bool rotated : {false, true}) {
                if (placePiece(x, y, piece, rotated)) {
                    int score = calculateScore();
                    if (score > maxScore) {
                        maxScore = score;
                        bestX = x;
                        bestY = y;
                        bestRotated = rotated;
                    }
                    memcpy(arr, temp, sizeof(arr));
                }
            }
        }
    }

    if (bestX != -1 && bestY != -1) {
        placePiece(bestX, bestY, piece, bestRotated);
        cout << maxScore << endl;
    } else 
        cout << -1 << endl;
    
    return 0;
}