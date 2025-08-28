#define _CRT_SECURE_NO_WARNINGS
#include "stdio.h"
#include "sort.h"
SqList  creatSqlist() {
	SqList L;
	//初始化和 创建直接写到了一起去
	L.length = 0;
	L.elem = (int*)malloc(sizeof(int) * 20);
	if (!L.elem) exit(1);
	printf("请输入一个线性表的长度：");
	scanf("%d", &L.length);
	printf("请输入线性表的元素：");
	//下标为0的元素不存
	for (int i = 1; i <= L.length; i++) {
		scanf("%d", &L.elem[i]);
	}
	return L;
}
void print(SqList L) {
	//从下标为1开始
	for (int i = 1; i <= L.length; i++) {
		printf("%d ", L.elem[i]);
	}
}

int main() {
	SqList L =creatSqlist();
	//quickSort(&L,1,L.length);
	//selectSort(&L);
	//shellSort2(&L);
	MergeSort(&L, 1, L.length);
	print(L);



}

