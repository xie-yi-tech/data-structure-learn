#pragma once
#include "SqStack.h"
#define M 5
#define N 6

//声明 puzzle.c中的所有的函数
Status findPath(int maze[M + 2][N + 2], SqStack* s);
void printpuzzle(SqStack *s);
