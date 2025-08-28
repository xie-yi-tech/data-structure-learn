#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "SqStack.h"
#include "hou.h"
//直接字符入栈，不是数字


//1.写一个方法用于计算三个字符：
char operatee(char a, char temp, char b) {
	int result = 0;
	//将字符转化为数字
	int int_a = a - 48;
	int int_b = b - 48;
	switch (temp) {
	case '+':
		result = int_a + int_b;
		break;
	case '-':
		result = int_a - int_b;
		break;
	case '*':
		result = int_a * int_b;
		break;

	case '/':
		if (int_b != 0) result = int_a / int_b;
		else  printf("error");
		break;
	}
	return result + '0';
}

int funny() {
	char result;
	//1.获取一个表达式
	printf("请输入一个后缀表达式：(用#表示结束：）\n");
	char arr[100] = { 0 };
	gets(arr);
	//2，循环获取每一个字符
	int i = 0;
	SqStack s;
	initStack(&s);
	while (arr[i] != '#') {
		if ('0' < arr[i] && '9' > arr[i]) push(&s, arr[i]); 
		else {
			//如果不是数字就计算结果然后入栈
			char a;
			char b;
			pop(&s, &a);
			pop(&s, &b);
			char ch=operatee(b, arr[i], a);
			push(&s, ch);
		}
		i++;
	}
	getTopELem(s, &result);
	return( result- '0');//把一个字符变为一个数字
}