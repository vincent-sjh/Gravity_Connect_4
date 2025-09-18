/********************************************************
*	Judge.h : 用于棋局评判的辅助函数                    *
*	张永锋                                              *
*	zhangyf07@gmail.com                                 *
*	2010.8                                              *
*********************************************************/

/*
    用于检测给定棋局是否为某一方的胜局或是否出现了平局
    这些函数你可能会使用，也可能不需要使用这些函数，这取决于你自己的策略
*/

#ifndef EDG_H_
#define EDG_H_

bool userchaneWin(int x, int y, int M, int N, int** board);
bool machinechaneWin(int x, int y, int M, int N, int** board);
void boardtotop(int M, int N, int** board, int* top);
void clear(int M, int N, int** board);

#endif
