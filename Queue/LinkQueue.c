#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
#include "LinkQueue.h"
#include "stdlib.h"
#include <stdio.h>


//l,l链队的初始化
Status InitLinkQueue(LinkQueue* Q) {
	//front和rear 一起指向一个空的头节点
	Q->front = Q->rear = (QueuePtr)malloc(sizeof(Qnode));
	if (!(Q->front)) exit(1);
	Q->front->next=NULL;
	return OK;
}
//2.链队列的销毁
Status destroyQueue(LinkQueue* Q) {
	//从头节点开始，依次释放所有的节点
	while (Q->front) {
		QueuePtr p = Q->front->next;
		free(Q->front);
		Q->front = p;
	}
	return OK;
	//方法二：
	//反正rear用不上，闲着也是闲着，就直接把p换成了Q.rear
	/*while (Q->front) {
		Q->rear = Q->front->next;
		free(Q->front);
		Q->front = Q->rear;
	}*/
}
//3.将元素e入队
Status enterLinkQueue(LinkQueue* Q,QElemType e) {
	QueuePtr p=(QueuePtr)malloc(sizeof(Qnode));
	if (!p) exit(1);
	p->data=e;
	p->next = NULL;
	Q->rear->next = p;
	Q->rear = p;
	return OK;
}
//4.链队列上的出队
Status deleteLinkQueue(LinkQueue* Q, QElemType* e) {
	//当没有元素的时候
	if (Q->front == Q->rear)  return ERROR;
	QueuePtr p = Q->front->next;
	*e = p->data;//记录下被删除的元素
	Q->front->next = p->next;
	//如果只有一个元素，此时的rear指针也要动  
	if (Q->rear == p) Q->rear = Q->front;
	free(p);
	return OK;
}
//5.链队列中对头元素的值
Status getHeadELem(LinkQueue Q,QElemType *e) {
	//当没有元素的时候
	if (Q.front == Q.rear)  return ERROR;
	e = Q.front->next->data;
	return OK;
}
//6.打印一个链队中所有的元素
void printt(LinkQueue Q) {
	QueuePtr p=Q.front->next;//直接指向第一个元素
	while (p) {
		printf("%d ", p->data);
		p = p->next;
	}
}
//7.求链队列的长度
int getLength(LinkQueue Q) {
	int count = 0;
	QueuePtr p = Q.front;//直接指向第一个元素
	while (p) {
		p = p->next;
		count++;
	}
	return count - 1;
}

