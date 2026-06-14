#include <iostream>
#include <cmath>
#include <climits>

using namespace std;

int states = 0;

/*
  this function checks if a number is prime
  in this game 1 and 2 are treated as prime numbers
*/
bool isprime(int x) {
    if (x <= 2) return true;
    if (x % 2 == 0) return false;

    int limit = (int)sqrt(x);

    for (int i = 3; i <= limit; i += 2) {
        if (x % i == 0) return false;
    }

    return true;
}

/*
  this function checks if the state is terminal
  the state is terminal when all packs are prine
*/
bool terminal(int state[], int n) {
    for (int i = 0; i < n; i++) {
        if (!isprime(state[i])) return false;
    }

    return true;
}

/*
  this function gives the value of a terminal state
  if it is program turn then the program loses
  if it is opponent turn then the program wins
*/
int utility(int state[], int n, int turn) {
    states++;

    int maxv = state[0];

    for (int i = 1; i < n; i++) {
        if (state[i] > maxv) maxv = state[i];
    }

    if (turn == 1) return -maxv;
    return maxv;
}

/*
  this function expands the state
  it splits every non prime pack into two packs
*/
int expand(int state[], int n, int succ[][50], int succSize[]) {
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (!isprime(state[i])) {
            int pack = state[i];

            for (int a = 1; a <= pack / 2; a++) {
                int b = pack - a;
                int size = 0;

                for (int j = 0; j < i; j++) {
                    succ[count][size++] = state[j];
                }

                succ[count][size++] = a;
                succ[count][size++] = b;

                for (int j = i + 1; j < n; j++) {
                    succ[count][size++] = state[j];
                }

                succSize[count] = size;
                count++;
            }
        }
    }

    return count;
}

int maxvalue(int state[], int n);
int minvalue(int state[], int n);

/*
  this function is for the program turn
  it chooses the maximum value
*/
int maxvalue(int state[], int n) {
    states++;

    if (terminal(state, n)) {
        return utility(state, n, 1);
    }

    int best = INT_MIN;
    int succ[500][50];
    int succSize[500];

    int count = expand(state, n, succ, succSize);

    for (int i = 0; i < count; i++) {
        int value = minvalue(succ[i], succSize[i]);

        if (value > best) {
            best = value;
        }
    }

    return best;
}

/*
  this function is for the opponent turn
  it chooses the minimum value
*/
int minvalue(int state[], int n) {
    states++;

    if (terminal(state, n)) {
        return utility(state, n, 0);
    }

    int best = INT_MAX;
    int succ[500][50];
    int succSize[500];

    int count = expand(state, n, succ, succSize);

    for (int i = 0; i < count; i++) {
        int value = maxvalue(succ[i], succSize[i]);

        if (value < best) {
            best = value;
        }
    }

    return best;
}

/*
  this function prints the state
  it prints comma between packs
*/
void printstate(int state[], int n) {
    for (int i = 0; i < n; i++) {
        cout << state[i];

        if (i < n - 1) {
            cout << ",";
        }
    }
}

/*
  main function reads the input
  then it finds the best next state using minimax
*/
int main() {
    int n;

    cout << "enter current position: ";
    cin >> n;

    int state[50];

    for (int i = 0; i < n; i++) {
        cin >> state[i];
    }

    int succ[500][50];
    int succSize[500];

    int count = expand(state, n, succ, succSize);

    states += count;

    int bestValue = INT_MIN;
    int bestState[50];
    int bestSize = 0;

    if (count == 0) {
        bestSize = n;

        for (int i = 0; i < n; i++) {
            bestState[i] = state[i];
        }
    }
    else {
        for (int i = 0; i < count; i++) {
            int value = minvalue(succ[i], succSize[i]);

            if (value > bestValue || bestSize == 0) {
                bestValue = value;
                bestSize = succSize[i];

                for (int j = 0; j < bestSize; j++) {
                    bestState[j] = succ[i][j];
                }
            }
        }
    }

    cout << "the best successor state from this state is ";
    printstate(bestState, bestSize);
    cout << endl;

    cout << "the number of states evaluated is " << states;

}