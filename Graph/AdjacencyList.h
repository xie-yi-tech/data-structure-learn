#define _CRT_SECURE_NO_WARNINGS
#include "head.h"

//定义一个边结点的类型
typedef struct ArcNode {
	int position;//该边所指向 的顶点的位置
	struct ArcNode* nextarc;//指向下一条边的指针
	int info;//和边相关的信息（权）
}ArcNode;

//定义一个顶点的结点结构
typedef struct Vnode {
	ElemType data;//顶点的信息
	ArcNode* firstarc;//指向第一个边结点的指针
}VNode, AdjList[MVNum];  //AdjList类型表示一个邻接表类型
//AdjList v 相当于 VNode v[MVMun]  AdjList 表示一个长度为MVNum的数组类型


//定义一个图的类型
typedef struct {
	int arcnum;//边的个数
	int vexnum;//顶点的个数
	AdjList v;//邻接表
}ALGraph;


Status creatUDG(ALGraph *G);
int getposition(ALGraph G, ElemType e);