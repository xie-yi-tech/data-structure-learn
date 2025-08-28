#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "stdlib.h"
#include "head.h"
//串：内容受限制的线性表
//所有的空串都是相等的 内容都是空，长度都是0
//串： 逻辑结构（有ADT）
//顺序存储结构  链式存储结构  （存储结构）
// 顺序串  链串

typedef struct {
	char* ch;  //动态定义，是数组名 
	//王卓老师的是 char ch[MAXSIZE+1] 存储串的一位数组，我估计没有放满，才会有length这个属性
	int length;//数组的长度
}SString;


//1，生成一个串
Status StrAssign(SString*S, char* chars) {
	//if (S->ch) free(S->ch);//释放S原有的空间//free会报错，因为free的内存必须是 malloc或者realloc的内存
	//求chars的长度 i(也可以用strlen）
	int i = 0;
	for (; chars[i] != '\0'; i++);//应该可以越界吧，只是指针（定义的数组）又不是数组
	if (!i) {S->ch = NULL; S->length = 0; }
	else {
		//为S分配长度为i的内存空间
		if (!(S->ch = (char*)malloc(sizeof(char) * i))) exit(OVERFLOW);
		//为S赋值
		for (int j = 0; j < i; j++) {
			S->ch[j] = chars[j];
		}
		 S->length = i;
	}
	return OK;
}
//2.打印一个串
void print(SString S) {
	//printf("%s\n", S.ch);   //abc[][] 
	for (int i = 0; i < S.length; i++) {
		printf("%c",S.ch[i]);
	}
	printf("\n");
}
//3.返回串的长度
int getLen(SString s) {
	return s.length;
}
//4.比较两个字符串
int compare(SString s, SString t) {
	//若S>t 返回值>0
	for (int i = 0; i < s.length && i < t.length; i++) {
		if (s.ch[i] != t.ch[i]) return s.ch[i] - t.ch[i];
	}//循环结束之后还没有return，表示两者公共长度部分均一致
	return s.length - t.length;
}
//5.把一个字符串清为空串
Status clearString(SString* s) {
	if (s->ch) { free(s->ch); s->ch = NULL; }//防止变成野指针
	s->length = 0;
	return OK;
}
//6.用t返回s1和s2连接成的新串(要带出结果）
Status concat(SString* t, SString s1, SString s2) {
	//if(T.ch) free(ch) //释放旧空间  //但是我的旧空间不一定是malloc realloc的啊
	if(! (t->ch = (char*)malloc((s1.length + s2.length) * sizeof(char)))) exit(OVERFLOW);
	t->length = s1.length + s2.length;
	//给分配好的空间分成两段初始化
	for (int i = 0; i < s1.length; i++) {
		//把t的 0-s1.length-1 分给 s1的 0-s1.length-1
		t->ch[i] = s1.ch[i];
	}
	for (int i = 0; i < s2.length; i++) {
		//把t的 s1.length-t.length-1 分给 s1的 0-s2.length-1
		t->ch[i+s1.length] = s2.ch[i];
	}
	return OK;
}
//7.用sub返回s中的第pos个字符起长度为len的字串(要带出结果）
Status subString(SString* sub, SString s, int pos, int len) {
	//length-pos是pos后面的所有元素，+1就表示超出了范围
	if (pos<1 || pos>s.length || len<0 || len>s.length - pos + 1) return ERROR;
	//if (sub->ch) free(sub->ch);//释放旧空间  防止空间的浪费 指的空间是随机值，释放了会导致程序修改
	if (!len) { sub->ch = NULL; sub->length = 0; }
	else {
		sub->ch = (char*)malloc(len * sizeof(char));
		if (!sub->ch) exit(OVERFLOW);
		//把元素复制过去
		for (int i = 0; i < len; i++) {
			//把sub的0---len-1  赋值为 s的pos-1----(pos+len-1)-1  再-1表示下标
			sub->ch[i] = s.ch[pos + i - 1];
		}
		sub->length = len;
	}
	return OK;
}
//8.串的模式匹配算法（BF算法）（Brute Force ）暴力法
int find(SString s, SString t) {//返回下标
	//用i j分别表示s  和t的 下标
	int i = 0; int j = 0;//如果不想从子串的第一位开始找，可以i=pos.表示从第pos位开始找，后面的代码不变
	while (i < s.length && j < s.length) {
		if (s.ch[i] == t.ch[j]) { ++i; ++j; }//再去匹配下一个字符
		else { i = i - j + 1; j = 0; }//先回退的 原来的位置，再+1向前一格
	}
	//循环结束了，就是有两种情况
	//1.j>=t.length 表示匹配成功.返回匹配的第一个字符的下标
	//2.i>=s.length 没有找到，匹配失败
	if (j >= t.length) return i - t.length;//(因为此时i和j都++了，超过了匹配得字符串)
	else  return -1;//匹配不成功

	//算法的时间复杂度：n是主串的长度，m是子串的长度
	// 最好：O（m)直接就是子串的长度
	//最坏:s=0000000001 t=001
	//主串前面n-m个位置都部分匹配到了子串的最后一个位置，（if语句执行最多）
	//即者n-m位各比较了m次，最后的m位也各比较了1次
	//总次数为：（n-m)*m+m  =(n-m-1)*m
	//若m<<n  则算法的复杂度是O(n*m)
}
//（KMP模式匹配）
int KMP(SString s, SString t) {
	int i = 0; int j = 0;
	while (i < s.length && j < s.length) {
		if (s.ch[i] == t.ch[j]) { ++i; ++j; }
		//else { j = next[j]; }//只修改了这里，就是 i不变 j后退，后退到哪由next[j]决定
	}
	if (j >= t.length)  return i - t.length;
	else  return -1;
}
//获取next数组
void get_next(SString s, int next[]) {
	next[0] = -1;
	int i = 0; int j = -1;
	while (i < getLen(s) - 1) {
		if (j == -1 || s.ch[i] == s.ch[j]) next[++i] = ++j;
		else j = next[j];
	}
	return next;
}
