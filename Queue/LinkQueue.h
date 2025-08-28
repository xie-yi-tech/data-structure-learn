#pragma once
#include "head.h"
//定义一个链队的节点类型(只是定义的节点）
typedef struct Qnode {
	QElemType data;
	struct Qnode* next;
}Qnode, * QueuePtr;

//之前的链表只需要一个指针LinkList L，就可以往后一直找到所有的元素
//队列的表示需要两个指针
//定义一个链队的类型（定义需要两个指针）
typedef struct {
	QueuePtr front;//队头指针,好像不变，一直都指向头节点
	QueuePtr rear;//队尾指针
	//为什么要多一个rear ，因为入队就要加入到队尾去，如果没有直接的一个rear，需要从头往下找，效率低下
}LinkQueue;

Status InitLinkQueue(LinkQueue* Q);
Status destroyQueue(LinkQueue* Q);
Status enterLinkQueue(LinkQueue* Q, QElemType e);
Status deleteLinkQueue(LinkQueue* Q, QElemType* e);
Status getHeadELem(LinkQueue Q, QElemType* e);
void printt(LinkQueue Q);
int getLength(LinkQueue Q);