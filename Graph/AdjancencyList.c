#define _CRT_SECURE_NO_WARNINGS
#include "stdio.h"
#include "stdlib.h"
#include "head.h"
#include "AdjacencyList.h"
//顺序队列的类型定义：
typedef struct {
	ElemType* base;//初始化的动态分配存储空间
	int queueSize;//这个也可以不写
	int front;   //头下标
	int rear;    //尾下标（其实是要插入的位置）
}SqQueue;
//1.初始化一个循环队列
Status InitQueue(SqQueue* Q) {
	Q->base = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
	if (!Q->base) exit(1);
	Q->front = Q->rear = 0;
	return OK;
}
//2.循环队列的入队
Status enterQueue(SqQueue* Q, ElemType e) {
	//队满
	if ((Q->rear + 1) % MAXSIZE == Q->front)  return ERROR;
	//新元素加入对尾
	Q->base[Q->rear] = e;
	//队尾指针+1
	Q->rear = (Q->rear + 1) % MAXSIZE;
	return OK;
}
//3.循环对列的出队
Status gooutQueue(SqQueue* Q, ElemType* e) {
	//队空
	if (Q->front == Q->rear) return ERROR;
	//保存队头元素
	*e = Q->base[Q->front];
	//队头指针+1
	Q->front = (Q->front + 1) % MAXSIZE;
	return OK;
}


//1，利用邻接表法创建一个无向网
Status creatUDG(ALGraph* G) {
	//1.输入总的顶点数 和边数
	printf("请输入一个图的顶点数和边数：");
	scanf("%d %d", &G->vexnum,&G->arcnum);
	//2.建立顶点表 
	for (int i = 0; i < G->arcnum; i++) {
		//依次输入点的信息存入顶点表
		printf("请输入第%d个顶点的值：");
		scanf("%c", &G->v[i].data);
		//让每一个表头结点的指针域都初始化为NULL
		G->v[i].firstarc = NULL;
	}
	//3.输入各个边,创建邻接表
	for (int k = 0; k < G->arcnum; k++) {
		ElemType e1, e2;
		printf("请输入第%d个边所依附的两个顶点值：");
		scanf("%c %c", &e1, &e2);
		int i = getposition(*G, e1);//*G才是G
		int j = getposition(*G,e2);
		//生成一个新的结点p1
		ArcNode* p1 = (ArcNode*)malloc(sizeof(ArcNode));
		if (!p1) exit(1);
		//邻接点的序号为j
		p1->position = j;
		//利用头插法把p1指向的结点给插进去
		p1->nextarc = G->v[i].firstarc;
		G->v[i].firstarc = p1;
		//因为是无向图，所以还有对称的操作
		ArcNode* p2 = (ArcNode*)malloc(sizeof(ArcNode));
		if (!p2) exit(1);
		p2->position = i;
		p2->nextarc = G->v[j].firstarc;
		G->v[j].firstarc = p2;
	}
	return OK;	
}
//2.定义一个方法确定一个顶点值在一个顶点表中的下标
int getposition(ALGraph G, ElemType e) {
	for (int i = 0; i < G.vexnum; i++) {
		if (G.v[i].data == e) return i;
	}
	return -1;
}
//3.无向图的邻接表存储法的广度遍历
void BFS(ALGraph G, ElemType v) {
	//先把V入队
	SqQueue Q;
	InitQueue(&Q);
	enterQueue(&Q, v);
	//创建一个visited数组
	int visited[30] = { 0 };
	//当队列不为空的时候
	while (Q.rear != Q.front) {
		//出队
		ElemType u = ' ';
		gooutQueue(&Q, u);
		//打印出队元素
		printf("%c ", u);
		int index=getposition(G, u);
		visited[index] = 1;
		//把出队元素所有的 没有访问过的邻接点全部入队
		ArcNode* p = G.v[index].firstarc;
		if (p != NULL) {
			while (p) {
				if (visited[p->position] == 0) {//这个邻接点没有被访问过才入队
					enterQueue(&Q, G.v[p->position].data);
					p = p->nextarc;
				}
			}
		}
	}
	//如果使用邻接矩阵，则BFS对于每一个被访问到了的顶点，都要循环被检测的矩阵的一整行，时间复杂度为0（n……2）
	//如果使用邻接表，虽然有2e个表结点，但是只需要扫描e个结点即可，加上访问n个头节点的时间，所以总的时间复杂度是0（n+e）

}