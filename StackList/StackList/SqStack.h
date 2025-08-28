#pragma once
#include"head.h"
//创建头文件用来声明.c文件中的函数

//顺序栈的表示
typedef struct {
	ElemType* base;//栈底指针
	ElemType* top;//栈顶指针的上一个元素（压栈该存入的位置）
	int stacksize;//栈可用的最大容量
}SqStack;
//实现一系列函数的声明
Status initStack(SqStack *s);
Status isEmpty(SqStack s);
int getLength(SqStack s);
Status clearStack(SqStack* s);
Status destorySatck(SqStack* s);
Status push(SqStack* s, ElemType e);
Status pop(SqStack* s,ElemType *e);
Status getTopELem(SqStack s, ElemType* e);
void  print(SqStack s);




