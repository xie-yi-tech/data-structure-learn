#pragma once
#include "STring.h"
#include <string.h>

//char chars[100] = "";//不能写char *chars="";，
////因为chars是一个指针，但是没有为它分配实际的内存空间，再c语言中，使用指针之前需要为它分配存储空间
////更改：char *chars=(char*)malloc(100*sizeof(char))或者上面直接用数组
////char* chars = (char*)malloc(100 * sizeof(char)); if (chars == NULL) return 1;(防止分配失败)
//printf("请输入一个字符串:");
//fgets(chars, sizeof(chars), stdin);
//printf("%s", chars);
int main() {
	SString s1;
	SString t;
	char chars[100] = "";
	//给s添加元素
	printf("请输入你要添加的字符串：");
	gets(chars);
	StrAssign(&s1, chars);
	printf("添加成功！\n");
	printf("此时的串为：");
	print(s1);
	printf("这个串的长度为：%d\n\n", getLen(s1));

	SString s2;
	char chars2[100] = "";
	//给s添加元素
	printf("请输入你要添加的字符串：");
	gets(chars2);
	StrAssign(&s2, chars2);
	printf("添加成功！\n");
	printf("此时的串为：");
	print(s2);
	printf("\n");

	//printf("比较这两个串：");
	//printf("%d\n\n", compare(s1, s2));

	//printf("把这两个串连接在一起\n");
	//concat(&t, s1, s2);//这里的方法内部 会对t初始化
	//printf("连接之后的结果为：");
	//print(t);

	//printf("\n");
	//int i = 0; int j = 0;
	//SString sub;//用于带出结果，方法内部会对他初始化
	//printf("请输入你要从第几个元素开始截取子串：");
	//scanf("%d", &i);
	//printf("请输入你要截取子串的长度:" );
	//scanf("%d", &j);
	//subString(&sub, s2, i,j);
	//printf("截取之后的结果为：");
	//print(sub);
	//printf("子串的长度为:%d\n",getLen(sub));

	//printf("开始的下标为：%d\n",find(s1, s2));
		

	


	



	return 0;
}
