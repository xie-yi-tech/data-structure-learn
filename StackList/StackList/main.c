#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "LinkStack.h"
#include "puzzle.h"
#include "zhong.h"
#include "hou.h"
#include "string.h"
  /* int main() {
	SqStack s;
	ElemType e;
	initStack(&s);
	printf("请输入你要入栈的元素：");
	scanf("%d", &e);
	push(&s, e);
	printf("入栈成功!\n");
	printf("请再次输入你要入栈的元素:");
	scanf("%d", &e);
	push(&s, e);
	printf("入栈成功\n");
	printf("显示栈中的元素：");
	print(s);
	printf("\n");
	getTopELem(s, &e);
	printf("显示栈顶元素：%d\n",e);
	printf("弹出栈顶元素：");
	printf("弹出成功！\n");
	pop(&s, &e);
	printf("弹出的元素为：%d\n", e);
	printf("弹出元素%d之后的栈为：",e);
	print(s);*/


	//迷宫问题
	//int maze[M + 2][N + 2] = {
	//{1,1, 1, 1, 1, 1, 1,1},
	//{1,0 ,0 ,1, 1 ,1, 1,1},
	//{1,1, 0, 0, 0, 0 ,1,1},
	//{1,1 ,1 ,1 ,1 ,0 ,1,1},
	//{1,1 ,0 ,1, 1, 0, 0,1},
	//{1,1, 0, 0, 0, 0 ,0,1},
	//{1,1, 1, 1, 1, 1, 1,1}};

	//SqStack s;	
	//initStack(&s);
	////这个栈要初始化 分配空间
	////给这个方向数组一个初始化
	//findPath(maze, &s);
	////怎么回事，出来了之后就base和top指向同一个地方了，都指向base
	////可是方法里面都不是z这个样子的
	//printpuzzle(&s);

	////表达式的计算
	//printf("%d", GetReasult());
//
////链栈的ADT的实现
 //int main(){
	////1.定义一个链栈
	//LinkStack S;
	//ElemType e;
	////2.初始化
	//initLinkStack(&S);
	////3.压栈
	//printf("请输入你要入栈的元素：");
	//scanf("%d", &e);
	//push1(&S, e);
	//printf("入栈成功!\n");
	//printf("请再次输入你要入栈的元素:");
	//scanf("%d", &e);
	//push1(&S, e);
	//printf("入栈成功\n");
	//printf("请再次输入你要入栈的元素:");
	//scanf("%d", &e);
	//push1(&S, e);
	//printf("入栈成功\n");
	//printf("请再次输入你要入栈的元素:");
	//scanf("%d", &e);
	//push1(&S, e);
	//printf("入栈成功\n");
	////4.显示栈中元素
	//printf("显示栈中的元素：");
	//printt(S);
	//printf("\n");
	////5.取得栈顶元素
	//e=getTop(S);
	//printf("显示栈顶元素：%d\n", e);
	////6.弹栈
	//printf("弹出栈顶元素：");
	//printf("弹出成功！\n");
	//pop1(&S, &e);
	//printf("弹出的元素为：%d\n", e);
	//printf("弹出元素%d之后的栈为：", e);
	//printt(S);

int main() {
	test1();
	printf("\n");
	test1();
	printf("\n");
	test2();
	printf("\n");
	test2();
}
