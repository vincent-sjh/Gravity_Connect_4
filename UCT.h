#ifndef UCT_H
#define UCT_H

#include "Point.h"
#include <vector>
#include <cmath>
#include <cstdlib>
#include "Judge.h"
#include <ctime>
#include "Strategy.h"
#include "edg.h"

using namespace std;

const double timeLimit{ 2.700 * CLOCKS_PER_SEC };


class Node {
    public:
    // ?????
    Node* parent;
    // ?????		
    vector<Node*> children;

    // ????
    //???????????
    bool isMachine;
    // ????????
    Point* point;

    // ????????????????????
    // ??????
    int visitCount;
    // ??????
    int winScore;

    // ???????
    bool isTieNode;
    // ???????
    bool isWinNode;
    bool isLoseNode;


    Node(Node* parent, Point* point) {
        if (parent != nullptr) {
            this->parent = parent;
            this->isMachine = !parent->isMachine;
            this->point = point;
            this->visitCount = 0;
            this->winScore = 0;
            this->isTieNode = false;
            this->isWinNode = false;
            this->isLoseNode = false;
        } else {
            this->parent = nullptr;
            this->isMachine = false;
            this->point = point;
            this->visitCount = 0;
            this->winScore = 0;
            this->isTieNode = false;
            this->isWinNode = false;
            this->isLoseNode = false;
        }
    }

};

void update(Node* u, int dw) {
    u->visitCount++;
    u->winScore += dw;
}

double ucber(Node* u, int N) {
    double ucb = (double)u->winScore / u->visitCount + (0.70) * sqrt(2 * log(N) / u->visitCount);
    return ucb;
}

void back_propagate(Node* u, int dw) {
    int delta = dw;
    while (u != nullptr) {
        update(u, delta);
        delta = -delta;
        u = u->parent;
    }
}

Node* best_child(Node* u) {
    int N = u->visitCount;
    double I_max = -1000;
    Node* r = nullptr;
    for (auto v : u->children) {
        double I = ucber(v, N);
        if (I > I_max) {
            I_max = I;
            r = v;
        }
    }
    return r;
}

Node* win_child(Node* u) {
    
    double I_max = -1000;
    Node* r = nullptr;
    for (auto v : u->children) {
        double I = (double)v->winScore/v->visitCount;
        if (I > I_max) {
            I_max = I;
            r = v;
        }
    }
    return r;
}




void board2top(int M, int N, int** board, int* top) {
    for (int i = 0; i < N; i++) {
        int j = M - 1;
        while (j >= 0 && board[j][i] != 0) {
            j--;
        }
        top[i] = j + 1;
    }
}

Node* expand(Node* u, int M, int N, int* top, int** board) {
    vector<Point> nextmove;
    for (int i = 0; i < N; i++) {
        if (top[i] == 0) continue;
        bool flag = false;
        for (Node* v : u->children) {
            if (v->point->x == top[i] - 1 && v->point->y == i) {
                flag = true;
            }
        }
        if (flag) continue;
        nextmove.push_back(Point(top[i] - 1, i));
    }
    int r = rand() % nextmove.size();
    Point* p = new Point(nextmove[r].x, nextmove[r].y);
    Node* v = new Node(u, p);
    u->children.push_back(v);
    board[p->x][p->y] = v->isMachine ? 2 : 1;
    board2top(M, N, board, top);

    if (v->isMachine) {
        if (machinechaneWin(p->x, p->y, M, N, board))
        {
            v->isWinNode = true;
        } else {
            if (isTie(N, top)) {
                v->isTieNode = true;
            }

        }
    } else {
        if (userchaneWin(p->x, p->y, M, N, board))
        {
            v->isWinNode = true;
        } else {
            if (isTie(N, top)) {
                v->isTieNode = true;
            }
        }
    }
    return v;
}

bool abletoexpand(Node* u, int M, int N, int* top, int** board) {
    int r = 0;
    for (int i = 0; i < N; i++) {
        if (top[i] != 0) {
            r++;
        }
    }
    int s = u->children.size();
    if (s < r) {
        return true;
    }
    return false;
}

Node* select(Node* u, int M, int N, int* top, int** board) {

    while ((!u->isTieNode) && (!u->isWinNode)) {
        if (abletoexpand(u, M, N, top, board)) {
            return expand(u, M, N, top, board);
        } else {
            u = best_child(u);
            board[u->point->x][u->point->y] = u->isMachine ? 2 : 1;
            board2top(M, N, board, top);

        }
    }
    return u;
}

int default_policy(Node* u, int M, int N, int* top, int** board) {
    if (u->isWinNode) {
        return 1;
    } else if (u->isTieNode) {
        return 0;
    }
    bool userai=u->isMachine;


    //如果没有对手直接胜利的情况，那么随机选择一种下法，然后继续模拟下一回合机器AI的所有可能情�?
    bool turnMachine = u->isMachine;
    do {
        vector<Point> nextmove;
        for (int i = 0; i < N; i++) {
            if (top[i] == 0) continue;
            nextmove.push_back(Point(top[i] - 1, i));
        }
        int r = rand() % nextmove.size();
        turnMachine = !turnMachine;
        board[nextmove[r].x][nextmove[r].y] = turnMachine ? 2 : 1;
        board2top(M, N, board, top);

        if (turnMachine) {
            if (machinechaneWin(nextmove[r].x, nextmove[r].y, M, N, board)) {
                if(userai){
                    if(turnMachine)
                        return 1;
                    else
                        return -1;
                }else{
                    if(turnMachine)
                        return -1;
                    else
                        return 1;
                }
            } else {
                if (isTie(N, top)) {
                    return 0;
                }

            }
        } else {
            if (userchaneWin(nextmove[r].x, nextmove[r].y, M, N, board)) {
                if(userai){
                    if(turnMachine)
                        return 1;
                    else
                        return -1;
                }else{
                    if(turnMachine)
                        return -1;
                    else
                        return 1;
                }
            } else {
                if (isTie(N, top)) {
                    return 0;
                }
            }
        }
    } while (1);
}

void deletetree(Node* root) {
    if(root==nullptr) return;
    for (auto v : root->children) {
        deletetree(v);
    }
    delete root->point;
    delete root;
}

Point* UCT_search(Node* root, int M, int N, int** board, int noX, int noY) {

    int** doarb = new int* [M];
    for (int j = 0; j < M; j++) {
        doarb[j] = new int[N];
    }
    int* top = new int[N];

    double startTime = clock();
    for (int i = 0;i < 10000000;i++) {
        if (clock() - startTime > timeLimit) break;

        for (int j = 0; j < M; j++) {
            for (int k = 0; k < N; k++) {
                doarb[j][k] = board[j][k];
            }
        }

        board2top(M, N, doarb, top);
        Node* v = select(root, M, N, top, doarb);
        int dw = default_policy(v, M, N, top, doarb);
        back_propagate(v, dw);
    }
    delete[] top;
    clearArray(M, N, doarb);

    Node* best= win_child(root);
    Point* answer=new Point(best->point->x,best->point->y);

    deletetree(root);
    return answer;
}


#endif