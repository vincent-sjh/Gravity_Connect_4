#include "edg.h"
#include "Judge.h"


void boardtotop(int M, int N, int** board, int* top) {
    for (int i = 0; i < N; i++) {
        int j = M - 1;
        while (j >= 0 && board[j][i] != 0) {
            j--;
        }
        top[i] = j + 1;
    }
}

void clear(int M, int N, int** board) {
    for (int i = 0; i < M; i++) {
        delete[] board[i];
    }
    delete[] board;
}


bool machinechaneWin(int x, int y, int M, int N, int** board) {
    if (machineWin(x, y, M, N, board)) return true;
    int* top = new int[N];
    boardtotop(M, N, board, top);

    int** board4 = new int* [M];
    for (int j = 0; j < M; j++) {
        board4[j] = new int[N];
        for (int k = 0; k < N; k++) {
            board4[j][k] = board[j][k];
        }
    }
    //??user???????user?????????false
    for (int i = 0; i < N; i++) {
        if (top[i] == 0) continue;

        board4[top[i] - 1][i] = 1;
        if (userWin(top[i] - 1, i, M, N, board4)) {
            clear(M, N, board4);
            delete[] top;
            return false;
        }
        board4[top[i] - 1][i] = 0;
    }
    clear(M, N, board4);

    int chane_x, chane_y;
    bool chane = false;
    int** board2 = new int* [M];
    for (int j = 0; j < M; j++) {
        board2[j] = new int[N];
        for (int k = 0; k < N; k++) {
            board2[j][k] = board[j][k];
        }
    }
    for (int i = 0; i < N; i++) {
        if (top[i] == 0) continue;

        board2[top[i] - 1][i] = 2;
        if (machineWin(top[i] - 1, i, M, N, board2)) {
            chane_x = top[i] - 1;
            chane_y = i;
            chane = true;
            break;
        }
        board2[top[i] - 1][i] = 0;
    }
    clear(M, N, board2);

    if (chane) {
        board[chane_x][chane_y] = 1;
        if (userWin(chane_x, chane_y, M, N, board)) {
            delete[] top;
            return false;
        }
        boardtotop(M, N, board, top);
        //?????????????
        int** board3 = new int* [M];
        for (int j = 0; j < M; j++) {
            board3[j] = new int[N];
            for (int k = 0; k < N; k++) {
                board3[j][k] = board[j][k];
            }
        }
        for (int i = 0; i < N; i++) {
            if (top[i] == 0) continue;

            board3[top[i] - 1][i] = 2;
            if (machineWin(top[i] - 1, i, M, N, board3)) {
                clear(M, N, board3);
                delete[] top;
                return true;
            }
            if (machinechaneWin(top[i] - 1, i, M, N, board3)) {
                clear(M, N, board3);
                delete[] top;
                return true;
            }
            board3[top[i] - 1][i] = 0;
        }
        clear(M, N, board3);
        delete[] top;
        return false;
    } else {
        delete[] top;
        return false;
    }
    return false;
}

bool userchaneWin(int x, int y, int M, int N, int** board) {
    if (userWin(x, y, M, N, board)) return true;
    int* top = new int[N];
    boardtotop(M, N, board, top);

    int** board4 = new int* [M];
    for (int j = 0; j < M; j++) {
        board4[j] = new int[N];
        for (int k = 0; k < N; k++) {
            board4[j][k] = board[j][k];
        }
    }
    //??machine???????machine?????????false
    for (int i = 0; i < N; i++) {
        if (top[i] == 0) continue;

        board4[top[i] - 1][i] = 2;
        if (machineWin(top[i] - 1, i, M, N, board4)) {
            clear(M, N, board4);
            delete[] top;
            return false;
        }
        board4[top[i] - 1][i] = 0;
    }
    clear(M, N, board4);

    int chane_x, chane_y;
    bool chane = false;
    int** board2 = new int* [M];
    for (int j = 0; j < M; j++) {
        board2[j] = new int[N];
        for (int k = 0; k < N; k++) {
            board2[j][k] = board[j][k];
        }
    }
    for (int i = 0; i < N; i++) {
        if (top[i] == 0) continue;

        board2[top[i] - 1][i] = 1;
        if (userWin(top[i] - 1, i, M, N, board2)) {
            chane_x = top[i] - 1;
            chane_y = i;
            chane = true;
            break;
        }
        board2[top[i] - 1][i] = 0;
    }
    clear(M, N, board2);

    if (chane) {
        board[chane_x][chane_y] = 2;
        if (machineWin(chane_x, chane_y, M, N, board)) {
            delete[] top;
            return false;
        }
        boardtotop(M, N, board, top);
        //?????????????
        int** board3 = new int* [M];
        for (int j = 0; j < M; j++) {
            board3[j] = new int[N];
            for (int k = 0; k < N; k++) {
                board3[j][k] = board[j][k];
            }
        }
        for (int i = 0; i < N; i++) {
            if (top[i] == 0) continue;

            board3[top[i] - 1][i] = 1;
            if (userWin(top[i] - 1, i, M, N, board3)) {
                clear(M, N, board3);
                delete[] top;
                return true;
            }
            if (userchaneWin(top[i] - 1, i, M, N, board3)) {
                clear(M, N, board3);
                delete[] top;
                return true;
            }
            board3[top[i] - 1][i] = 0;
        }
        clear(M, N, board3);
        delete[] top;
        return false;
    } else {
        delete[] top;
        return false;

    }
    return false;
}