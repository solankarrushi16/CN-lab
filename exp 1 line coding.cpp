
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

const int ROWS = 5;
const int COLS = 300;
const int BIT_WIDTH = 8;

char grid[ROWS][COLS];

void clearGrid() {
    for(int i = 0; i < ROWS; i++)
        for(int j = 0; j < COLS; j++)
            grid[i][j] = ' ';
}

void horizontal(int row, int start, int len) {
    for(int i = start; i < start + len; i++)
        grid[row][i] = '-';
}

void vertical(int col, int r1, int r2) {
    if(r1 > r2)
        swap(r1, r2);

    for(int i = r1; i <= r2; i++)
        grid[i][col] = '|';
}

void printWave(string data, vector<int> first, vector<int> second) {
    clearGrid();

    int x = 0;

    for(int i = 0; i < data.length(); i++) {

        if(i > 0 && second[i - 1] != first[i])
            vertical(x, second[i - 1], first[i]);

        horizontal(first[i], x, BIT_WIDTH / 2);
        horizontal(second[i], x + BIT_WIDTH / 2, BIT_WIDTH / 2);

        if(first[i] != second[i])
            vertical(x + BIT_WIDTH / 2, first[i], second[i]);

        x += BIT_WIDTH;
    }

    cout << "\nData :  ";
    for(char b : data)
        cout << "   " << b << "    ";

    cout << "\n+V    ";
    for(int i = 0; i < x; i++)
        cout << grid[0][i];

    cout << "\n 0    ";
    for(int i = 0; i < x; i++)
        cout << grid[2][i];

    cout << "\n-V    ";
    for(int i = 0; i < x; i++)
        cout << grid[4][i];

    cout << "\n";
}

void unipolarNRZ(string data) {
    vector<int> first, second;

    for(char b : data) {
        int row = (b == '1') ? 0 : 2;
        first.push_back(row);
        second.push_back(row);
    }

    cout << "\n========== 1. UNIPOLAR NRZ ==========\n";
    printWave(data, first, second);
}

void polarNRZ(string data) {
    vector<int> first, second;

    for(char b : data) {
        int row = (b == '1') ? 0 : 4;
        first.push_back(row);
        second.push_back(row);
    }

    cout << "\n========== 2. POLAR NRZ ==========\n";
    printWave(data, first, second);
}

void nrzI(string data) {
    vector<int> first, second;

    int row = 4;

    for(char b : data) {
        if(b == '1')
            row = (row == 4) ? 0 : 4;

        first.push_back(row);
        second.push_back(row);
    }

    cout << "\n========== 3. NRZ-I ==========\n";
    printWave(data, first, second);
}

void bipolarAMI(string data) {
    vector<int> first, second;

    int last = 4;

    for(char b : data) {
        int row;

        if(b == '0') {
            row = 2;
        }
        else {
            row = (last == 4) ? 0 : 4;
            last = row;
        }

        first.push_back(row);
        second.push_back(row);
    }

    cout << "\n========== 4. BIPOLAR AMI ==========\n";
    printWave(data, first, second);
}

void manchester(string data) {
    vector<int> first, second;

    for(char b : data) {
        int row = (b == '1') ? 0 : 4;
        int opposite = (row == 0) ? 4 : 0;

        first.push_back(row);
        second.push_back(opposite);
    }

    cout << "\n========== 5. MANCHESTER ==========\n";
    printWave(data, first, second);
}

void differentialManchester(string data) {
    vector<int> first, second;

    int level = 0;

    for(char b : data) {

        if(b == '0')
            level = (level == 0) ? 4 : 0;

        first.push_back(level);

        level = (level == 0) ? 4 : 0;

        second.push_back(level);
    }

    cout << "\n========== 6. DIFFERENTIAL MANCHESTER ==========\n";
    printWave(data, first, second);
}

int main() {
    string data;

    cout << "\n========================================\n";
    cout << "          DIGITAL LINE ENCODING\n";
    cout << "========================================\n";

    cout << "\nEnter binary data: ";
    cin >> data;

    if(data.length() * BIT_WIDTH > COLS) {
        cout << "Input too long! Enter maximum 37 bits.\n";
        return 0;
    }

    for(char c : data) {
        if(c != '0' && c != '1') {
            cout << "Invalid input! Enter only 0 and 1.\n";
            return 0;
        }
    }

    cout << "\nInput Sequence: " << data << "\n";

    unipolarNRZ(data);
    polarNRZ(data);
    nrzI(data);
    bipolarAMI(data);
    manchester(data);
    differentialManchester(data);

    cout << "\n========================================\n";
    cout << "           ENCODING COMPLETED\n";
    cout << "========================================\n";

    return 0;
}
