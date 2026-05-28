#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

const int GRID_SIZE = 10;
const int SOLUTE_COUNT = 10;
const int MC_STEPS = 1000;
double TEMPERATURE = 1;

const double E_11 = -10.0;
const double E_10 = -2.0;
const double E_00 = 10.0;

inline double getPairEnergy(int s1, int s2) {
    if (s1 == 1 && s2 == 1) return E_11;
    if ((s1 == 1 && s2 == 0) || (s1 == 0 && s2 == 1)) return E_10;
    return E_00;
}

double calculateLocalEnergy(int matrix[][GRID_SIZE], int row, int col) {
    double energy = 0;
    if (col + 1 < GRID_SIZE) energy += getPairEnergy(matrix[row][col], matrix[row][col + 1]);
    if (row + 1 < GRID_SIZE) energy += getPairEnergy(matrix[row][col], matrix[row + 1][col]);
    if (col - 1 >= 0) energy += getPairEnergy(matrix[row][col - 1], matrix[row][col]);
    if (row - 1 >= 0) energy += getPairEnergy(matrix[row - 1][col], matrix[row][col]);
    return energy;
}

void initializeGrid(int matrix[][GRID_SIZE]) {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            matrix[i][j] = 0;

    int count = 0;
    while (count < SOLUTE_COUNT) {
        int row = rand() % GRID_SIZE;
        int col = rand() % GRID_SIZE;
        if (matrix[row][col] == 0) {
            matrix[row][col] = 1;
            count++;
        }
    }
}

int main() {
    srand(time(0));

    int matrix[GRID_SIZE][GRID_SIZE];
    initializeGrid(matrix);

    double currentEnergy = 0;
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            currentEnergy += calculateLocalEnergy(matrix, i, j);
    currentEnergy /= 2;

    for (int step = 0; step < MC_STEPS; step++) {
        int row1, col1, row2, col2;

        do {
            row1 = rand() % GRID_SIZE;
            col1 = rand() % GRID_SIZE;
        } while (matrix[row1][col1] != 1);

        do {
            row2 = rand() % GRID_SIZE;
            col2 = rand() % GRID_SIZE;
        } while (matrix[row2][col2] != 0);

        bool affected[GRID_SIZE][GRID_SIZE] = { false };

        affected[row1][col1] = true;
        if (row1 > 0) affected[row1 - 1][col1] = true;
        if (row1 < GRID_SIZE - 1) affected[row1 + 1][col1] = true;
        if (col1 > 0) affected[row1][col1 - 1] = true;
        if (col1 < GRID_SIZE - 1) affected[row1][col1 + 1] = true;

        affected[row2][col2] = true;
        if (row2 > 0) affected[row2 - 1][col2] = true;
        if (row2 < GRID_SIZE - 1) affected[row2 + 1][col2] = true;
        if (col2 > 0) affected[row2][col2 - 1] = true;
        if (col2 < GRID_SIZE - 1) affected[row2][col2 + 1] = true;

        double oldLocalEnergy = 0;
        for (int i = 0; i < GRID_SIZE; i++)
            for (int j = 0; j < GRID_SIZE; j++)
                if (affected[i][j])
                    oldLocalEnergy += calculateLocalEnergy(matrix, i, j);

        swap(matrix[row1][col1], matrix[row2][col2]);

        double newLocalEnergy = 0;
        for (int i = 0; i < GRID_SIZE; i++)
            for (int j = 0; j < GRID_SIZE; j++)
                if (affected[i][j])
                    newLocalEnergy += calculateLocalEnergy(matrix, i, j);

        double deltaE = newLocalEnergy - oldLocalEnergy;

        if (deltaE < 0 || (double)rand() / RAND_MAX < exp(-deltaE / TEMPERATURE)) {
            currentEnergy += deltaE;
        }
        else {
            swap(matrix[row1][col1], matrix[row2][col2]);
        }
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++)
            cout << matrix[i][j] << " ";
        cout << endl;
    }



    return 0;
}