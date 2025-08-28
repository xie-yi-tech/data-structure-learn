#define _CRT_SECURE_NO_WARNINGS
//和头文件链接起来
#include "swap.h"
//函数的定义
void swap(int a, int b) {
	int temp = a;
	a = b;
	b = temp;
}
