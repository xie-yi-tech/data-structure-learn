#define _CRT_SECURE_NO_WARNINGS
#include "LinkStack.h"
#include"head.h"
#include "string.h"
#include <stdio.h>
//1.链栈的初始化
void initLinkStack(LinkStack* s) {
	//构造一个空栈
	//s表示链栈的  指针的 地址
	*s = NULL;
}
//2.判断链栈是否为空
Status stackEmpty(LinkStack s) {
	return s == NULL;
}
//3.链栈的入栈
Status push1(LinkStack* s, ElemType e) {
	//生成一个新的节点p
	LinkStack p = (LinkStack)malloc(sizeof(StackNode));
	if (!p) exit(1);
	//将新生成的节点的数据域置为e
	p->data = e;
	//将新节点插入到栈顶
	p->next = (*s);
	//修改栈顶指针
	*s = p;
	return TRUE;
}
//4.链栈的出栈
Status pop1(LinkStack* s, ElemType* e) {
	if (s == NULL) return FALSE;
	*e = (*s)->data;
	//用一个临时变量p记录s
	LinkStack p = (*s);
	(*s) = (*s)->next;
	free(p);
	return TRUE;
}
//5.取出栈顶的元素
ElemType getTop(LinkStack s) {
	//有元素才能取出
	if (s != NULL) return s->data;
}
//6.显示链栈中的元素
void printt(LinkStack s) {
	LinkStack p = s;
	while (p) {
		printf("%d ", p->data);
		p = p->next;//别忘了指针要移动
	}
}



//练习1：序列2是否为序列1的弹栈序列
void test1() {
	//定义一个链栈并初始化
	LinkStack s;
	initLinkStack(&s);
	//1.输入序列1和序列2
	printf("请输入序列1（即要压栈的序列：");
	char input[256] = "";
	gets(input);
	printf("请输入序列2（即要弹栈的序列：");
	char output[256] = "";
	gets(output);
	
	//2.将序列1分割 并转化为整数并添加到链栈中
	char* p = input;
	while (*p != '\0') {
		int number = 0;
		//后面这个条件很重要
		while (*p != ' ' && *p != '\0') {
			int n = *p - '0';
			number = number * 10 + n;
			p++;
		}
		//把数字number压入栈中
		push1(&s, number);
		//很重要，因为当*p为\0的时候，会++ 不是\0 继续外循环
		if (*p != '\0') p++;
	}//循环结束之后，所有的数字都加入到链栈中了

	//3.把链栈中的数字逐一弹出拼接到字符串中
	//用来临时存储弹出的元素
	char temp[256] = "";
	while (s != NULL) {
		int i;
		pop1(&s, &i);
		//把弹出的数子转换为一个字符串
		//char *c = i + "";
		char c[100] = "";
		//利用sprintf函数把一个整数转化为字符串
		sprintf(c, "%d", i);
		//把字符串追加到temp数组中 
		//只会把c中串的部分添加过去，数组再大也不怕
		strcat(temp, c);
		strcat(temp, " ");
	}

		//4.比较字符串temp 和output
		for (int i = 0; i < strlen(output); i++) {
			if (temp[i] != output[i]) {
				printf("error"); return;
			}
		}
		printf("true");
}


//练习二：删除最外层的括号
void test2() {
	//核心思想：每一个原语，去掉最外面的两个括号，怎么样判断括号是不是最外面的呢？
	//利用栈，因为一个源于的每一个括号，都操作了之后（左括号入栈，右括号就出栈），就会刚好把一个栈清空
	//所以就是把每一个括号都放入栈中，但是要判断当时是否为空，就可以判断是不是原语的最外面元素
	//弹入之前，弹出之后，如果为空就不添加， 如果不为空就添加
	//每一个括号都要弹入弹出

	//1.输入字符串
	printf("请输入一个括号字符串：");
	char arr[100] = "";
	gets(arr);
	//2.定义一个栈并初始化
	int t;
	LinkStack s;
	initLinkStack(&s);
	//3.定义一个字符串用来接收结果
	char result[100] = "";
	//4.遍历字符串，把结果添加到栈中
	for (int i = 0;arr[i] != '\0'; i++) {
		//弹入之前，弹出之后，要判断栈是否为空，不是空就在result中添加元素
		//是空就证明是边上的括号，就不添加啊
		
		if (arr[i] == ')') pop1(&s, &t);
		//if (s != NULL)  strcat(result, &arr[i]);//char*类型，追加字符要用&
		//错误：会把arr[i]和后面的所有的元素都添加过去
		if (s != NULL) {
			//把字符转化为字符串
			char temp[2];
			temp[0] = arr[i];
			temp[1] = '\0';
			strcat(result,temp);
		}
		if (arr[i] == '(') push1(&s, arr[i]);
	}
	printf("结果为：%s", result);
}
