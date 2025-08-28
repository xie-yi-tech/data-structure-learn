#define _CRT_SECURE_NO_WARNINGS
#include "AdjacencyMatrix.h"
#include "stdio.h"

//1.用邻接矩阵法创建一个无向网(无向图，有向图，有向网类似）
Status creatGraph(AMGraph *G) {
	//1.输入总的节点数和总边数
	printf("请输入总的顶点数和总的边数：");
	scanf("%d %d", &G->vexnum, &G->arcnum);
	//2.依次输入点的信息存入顶点表中
	printf("请依次输入顶点的信息：");
	for (int i = 0; i < G->vexnum; i++) {
		scanf("%c", &G->vexs[i]);
	}
	//3.初始化邻接矩阵，使得每一个权值设置为最大值
	for (int i = 0; i < MVNum; i++) {
		for (int j = 0; j < MVNum; j++) {
			G->arcs[i][j] = MAXINT;
		}
	}
	//4.构造邻接矩阵
	for (int i = 0; i < G->arcnum; i++) {
		//输入一个边所依附的两个顶点值 和边的权值
		char c1=' ';
		char c2=' ';
		int weight=0;
		printf("请输入第%d条边所依附的定点值和权值：",i + 1);
		scanf("%c %c %d", &c1, &c2, &weight);
		//确定c1 c2的下标
		int i = getIndex(*G, c1);
		int j = getIndex(*G, c2);
		//将边<c1,c2>的权值设置为Weight
		G->arcs[i][j] =weight;
		//将<c1,c2>的对称边<c2,c1>权值设置为Weight
		G->arcs[j][i] = weight;
	}
	return OK;
//有向网：邻接矩阵是非对称矩阵，只需对G.ars[i][j]赋值，无需为G.arcs[j][i]赋值
//无向图：初始化邻接矩阵的时候，weight均为0  构造邻接矩阵的时候，weight均为1
}
//2.用邻接矩阵法创建一个无向图
Status creatGraph2(AMGraph* G) {
	//1.输入总的节点数和总边数
	printf("请输入总的顶点数和总的边数：");
	scanf("%d", &G->vexnum);
	scanf("%d", &G->arcnum);
	//2.依次输入点的信息存入顶点表中
	printf("请依次输入顶点的信息：");
	for (int i = 0; i < G->vexnum; i++) {
		scanf("%c", &G->vexs[i]);
	}
	//3.初始化邻接矩阵，使得每一个值设置为0
	for (int i = 0; i < MVNum; i++) {
		for (int j = 0; j < MVNum; j++) {
			G->arcs[i][j] =0;
		}
	}
	//4.构造邻接矩阵
	for (int i = 0; i < G->arcnum; i++) {
		//输入一个边所依附的两个顶点值 和边的权值
		char c1;
		char c2;
		printf("请输入第%d条边所依附的顶点值：", i + 1);
		scanf("%c", &c1);
		scanf("%c", &c2);
		//确定c1 c2的下标
		int i = getIndex(*G, c1);
		int j = getIndex(*G, c2);
		//将边<c1,c2>的值设置为1
		G->arcs[i][j] = 1;
		//将<c1,c2>的对称边<c2,c1>值设置为1
		G->arcs[j][i] = 1;
	}
	return OK;
}
//2.定义一个方法用于确定一个定点值 在顶点表中的下标
int getIndex(AMGraph G, ElemType e) {
	for (int i = 0; i < G.vexnum; i++) {
		if (G.vexs[i] == e)
			return i;
	}
	return -1;
}
//3.实现无向图的邻接矩阵的深度遍历
void GFS(AMGraph G, ElemType v) {
	//遍历一个开始元素为v的图
	//创建一个visited数组，这个数组的元素和顶点表一一对应
	int visited[MVNum] = { 0 };
	printf("%c ", v);//是字符就改成%c
	int index = getIndex(G, v);
	visited[index] = 1;
	//再逐层往下追踪
	for (int i = 0; i < G.vexnum; i++) {
		if (G.arcs[index][i] == 1 && visited[i] != 1) {
			//遍历一个开始元素为 G.vexs[i]的图
			GFS(G, G.vexs[i]);
		}
	}
	printf("\n");
	//用邻接矩阵来表示图，遍历每一个顶点都需要从头扫描该顶点所在的行，时间复杂度为0（n^2)
	//用邻接表来表示图，虽然有2e个表结点，但是只要扫描e个表结点就可以完成遍历，加上访问n个头节点的时间，所以时间复杂度为0（n+e）
	//结论：稠密图适用于再邻接矩阵上进行深度遍历，稀疏图适用于在邻接表上深度遍历
}
