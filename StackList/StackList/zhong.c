#include <stdio.h>
#include "SqStack.h"
#include "zhong.h"

//1.写一个方法用于
int precedence(char op) {
	switch (op) {
	case '+':
	case '-':return 1;
	case '*':
	case '/':return 2;
	case '(':return 0;
	case ')':return -1;
	case '#':return 4;//#的优先级最高
	}
	return -1;//非法运算符
}

//2.写一个方法用于比较ch当前字符 和e这个栈顶字符
char fun(char e, char ch) {
	int precedence_e = precedence(e);
	int predence_ch = precedence(ch);
	if (precedence_e > predence_ch) return '<';
	else if (precedence_e < predence_ch) return '>';
	else return '=';
}

//3.写一个方法用于计算三个字符：
char operate(char a, char temp, char b) {
	int result=0;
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
//4.核心方法
 int GetReasult() {
	 char result='0';
	//1,先获取一个表达式
	char arr[100] = { 0 };
	printf("请输入一个运算符(结束的时候包含一个#）:\n");
	gets(arr);
	//2.初始化两个栈（都是字符类型）
	SqStack s1;//s1用来存放 运算符
	initStack(&s1);//s2用来存放 操作数
	SqStack s2;
	initStack(&s2);
	//3.先在一个栈里面存放（#）方便后面的比较
	push(&s1, '#');
	//4.利用循环
	int i = 0;
	while(!isEmpty(s1)) {  //蓝猫老师的结束条件： （ch!='#'&&top(s1)!=‘#’）
		char e, temp, a, b;
		char ch = arr[i];
		if (ch>='0'&&ch<='9') {  push(&s2, ch);  i++; }//读入下一个字符
		else{//是一个字符
			getTopELem(s1, &e); 
			switch (fun(e,ch)) {//比较栈顶 符号和 ch的关系
			case '<':push(&s1, ch);   i++; break;//i++表示移动到下一个元素
			case '=':pop(&s1, &temp); i++; break;//两个符号相同，直接抵消
			case '>':pop(&s1, &temp);  pop(&s2, &b); pop(&s2, &a); push(&s2, operate(a, temp, b)); break;
				//注意：这里没有i++，也就是ch还保留在原位置，因为只是进行了前面的符号的操作
				//这个符号还要继续判断，回到while循环
			}
		}
		
	}
	//获取到最后的那个数字
	getTopELem(s2, &result);
	return (result-48);
}
 

 



