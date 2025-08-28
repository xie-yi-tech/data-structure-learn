#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
typedef struct {
	ElemType vexs[MVNum];//顶点表
	ArcType arcs[MVNum][MVNum];//邻接矩阵
	int vexnum, arcnum;//图的当前顶点数和边数
}AMGraph;      //邻接矩阵 和 顶点表 表示的图


Status creatGraph(AMGraph* G);
int getIndex(AMGraph G, ElemType e);
Status creatGraph2(AMGraph* G);
void GFS(AMGraph G, ElemType v);