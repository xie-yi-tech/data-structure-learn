#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
#include <stdlib.h>
#include <stdio.h>
#include "SqQueue.h"
//对列这种数据结构 是一种操作受限的线性表
//队列的逻辑结构  的对应的ADT
//ADT Queue{
//数据对象
//数据关系
//基本操作（考虑存储方式）
//}ADT Queue;

//顺序队列  链式对列
//队列的顺序表示：用一个一维数组 base[MaxQSize}


//1.初始化一个循环队列
Status InitQueue(SqQueue* Q) {
	Q->base = (QElemType*)malloc(sizeof(QElemType) * MAXQSIZE);
	if (!Q->base) exit(1);
	Q->front = Q->rear = 0;
	return OK;
}
//2，求循环队列的长度
int queueLength(SqQueue Q) {
	return (Q.rear - Q.front + MAXQSIZE) % MAXQSIZE;
	//因为当rear在下面的时候，计算结果是一个复数，是空白的值，加上MAX就是有元素的值
}
//3.循环队列的入队
Status enterQueue(SqQueue* Q, QElemType e) {
	//队满
	if ((Q->rear + 1) % MAXQSIZE == Q->front)  return ERROR; 
	//新元素加入对尾
	Q->base[Q->rear] = e;
	//队尾指针+1
	Q->rear = (Q->rear + 1) % MAXQSIZE;
	return OK;
}
//4.循环对列的出队
Status gooutQueue(SqQueue* Q, QElemType* e) {
	//队空
	if (Q->front == Q->rear) return ERROR;
	//保存队头元素
	*e = Q->base[Q->front];
	//队头指针+1
	Q->front = (Q->front + 1) % MAXQSIZE;
	return OK;
}
//5.取出对头的元素
QElemType getHead(SqQueue Q) {
	//队列不为空
	if (Q.front != Q.rear) return Q.base[Q.front];
}
//6.打印队列中的所有的元素
void print(SqQueue Q) {
	int i = Q.front;
	while (i != Q.rear) {
		printf("%d ", Q.base[i]);
		i = (i + 1) % MAXQSIZE;
	}
}




