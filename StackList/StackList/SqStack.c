#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
#include "stdlib.h"
#include "SqStack.h"
//栈和队列
//栈和队列是两种常用的数据结构
//栈和队列是限定了插入和删除只能在表的端点的  线性表
//栈和队列是线性表的子集，是插入和删除收到了限制的线性表
//栈：插入在最后 删除最后一个元素   队列；插入在最后 删除第一个元素
//队列一般用于排队问题，比如说打印机的打印是按照申请的顺序来打印的

//栈：
//1.定义：限定只能在表的一端进行插入和删除运算的线性表（只能在栈顶操作）
//2.逻辑结构：与线性表相同，仍然是一对一的关系
//3.存储结构：用顺序栈 或 链栈 存储均可，但是顺序栈最为常见
//4.运算规则：只能在栈顶做运算，且是后进先出（LIFO）原则
//5，栈和一般线性表有什么区别：只是运算规则不同  逻辑结构都是一对一，
//存储结构都是链式或顺序 ，运算规则一个是随机存取，一个是后进先出
// 6.方法进栈：当有多个方法嵌套时，后调用的先返回，栈
//队列：
//1.定义：头删尾插
//2.逻辑结构；与线性表相同，一对一
//3.存储结构：顺序队 或链队 但是顺序队更常见
//4.运算规则：只能在队首和队尾做运算，先进先出

//抽象数据类型是数据的逻辑结构的一种体现
//栈的抽象数据类型的定义
//ADT Stack{
//	数据对象：
//	数据关系：
//	基本操作：初始化，进栈，出栈等
//}
//具体操作的实现要看存储结构(顺序栈 链栈）

//1，用顺序存储
//top指针指向的是栈顶元素的上一个元素
//空栈的标志：base==top (结束条件）
//栈满了的标志：top-base==stacksize  top指针移动到外面去了
//上溢：栈满了，还要压入元素（错误）
//下溢：栈空了，还要弹出元素（一般作为结束条件）



//1.初始化一个顺序栈
Status initStack(SqStack* s) {
	s->base = (ElemType*)malloc(MAXSIZE * sizeof(ElemType));
	if (!(*s).base)   exit(1);
	s->top = s->base;
	s->stacksize = MAXSIZE;
	return TRUE;
}
//2.顺序栈判断是否为空
Status isEmpty(SqStack s) {
	if (s.top == s.base) return TRUE;
	else return FALSE;
}
//3.求顺序栈的长度
int getLength(SqStack s) {
	return s.top - s.base;
}
//4.清空顺序栈
Status clearStack(SqStack* s) {
	//指向结构体类型的指针
	//如果顺序栈存在的话
	if (s->base) s->top = s->base;
	return TRUE;
}
//5.销毁一个顺序栈
Status destorySatck(SqStack* s) {
	if (s->base) {//如果顺序栈存在的话
		free(s->base);//把一整个数组给释放了
		//此时s->base指针变成了一个野指针
		s->stacksize = 0;
		s->base = s->top = NULL;
		return TRUE;
	}
}
//6.顺序栈的入栈
Status push(SqStack* s, ElemType e) {
	//1.先排除栈满了的情况
	if (s->top - s->base == s->stacksize) return FALSE;
	*(s->top) = e;
	(s->top)++;
	return TRUE;
	//或者合并  *(s->top)++ = e;  *s.top++=e;*的优先级更高
}
//7.顺序栈的出栈
Status pop(SqStack* s,ElemType *e) {
	//用e返回弹出的值
	if (s->top == s->base) return FALSE;
	//直接top指针下移动，不需要修改值
	--s->top;
	*e = *(s->top);//指针所指向的值
	return TRUE;
}
//8.取顺序栈栈顶的元素
Status getTopELem(SqStack s, ElemType* e) {
	if (s.top == s.base) return FALSE;
	*e = *(s.top - 1);
	return TRUE;
}
//9.显示一个顺序栈的所有元素
void  print(SqStack s) {
	for (int i = 1; i <= s.top - s.base; i++) {
		printf("%c ", *(s.top - i));
	}
}
