#pragma once
#include "head.h"
//顺序队列的类型定义：
typedef struct {
	QElemType* base;//初始化的动态分配存储空间
	int queueSize;//这个也可以不写
	int front;   //头下标
	int rear;    //尾下标（其实是要插入的位置）
}SqQueue;

Status InitQueue(SqQueue* Q);
int queueLength(SqQueue Q);
Status enterQueue(SqQueue* Q, QElemType e);
Status gooutQueue(SqQueue* Q, QElemType* e);
QElemType getHead(SqQueue Q);
void print(SqQueue Q);