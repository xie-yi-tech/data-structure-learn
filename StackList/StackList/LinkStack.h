#pragma once
#include"head.h"
#include <stdio.h>

//链栈的表示：
//链栈式操作受限的单链表，只能在链表的头部操作
//链栈中指针的方向：从头指针开始依次往下
//注意事项：
//1.链表的头指针就是栈顶
// 就是栈顶，不是栈顶的后一位，就是栈顶，因为这是链表
//2.不需要头节点（会使操作变得麻烦）
//3.基本不存在栈满的情况
//4.空栈说明头指针指向空（没有元素可以指）
//5.插入和删除仅在栈顶执行

//栈和递归
//递归函数调用的实现
//层次：主函数       0层
//      第一次调用   1层
//      第二次调用   2层
//      。。。
//      第i次调用    i层
//最后调用的最先完成
//递归工作栈：递归程序运行期间使用的数据存储区
//工作记录：形参，局部变量，返回地址等
/* F（0）
	  F（1）
	  F（2）//一个一个进入递归工作栈之后就出栈
	  F(3)
		...
	  F(n-1)
	  F(n)*/


typedef struct StackNode {
	ElemType data;
	struct StackNode *next;
}StackNode,*LinkStack;

//1.链栈的初始化
void initLinkStack(LinkStack* s);
//2.判断链栈是否为空
Status stackEmpty(LinkStack s);
//3.链栈的入栈
Status push1(LinkStack* s, ElemType e);
//4.链栈的出栈
Status pop1(LinkStack* s, ElemType* e);
//5.取出栈顶的元素
ElemType getTop(LinkStack s);
//6.显示链栈中的元素
void printt(LinkStack s);
//练习一：
void test1();
//练习2
void test2();
