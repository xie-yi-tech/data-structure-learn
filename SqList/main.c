#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "SqList.h"
//int main()
//{
//	int i; ElemType j,e;
//	SqList L = creatList();
//	inputElem(&L);
//	printf("\n");
//	printf("输入之后的线性表为：");
//	print(L);
//	printf("线性表的长度为：%d\n", getLen(L));
//	printf("\n");
//
//	printf("请输入插入的位置和值：");
//	scanf("%d%d", &i, &j);
//	InsertList(&L, i, j);
//	printf("插入之后的顺序表为：");
//	print(L);
//	printf("插入之后顺序表的长度为：%d\n", getLen(L));
//	printf("\n");
//
//	printf("请输入要删除元素的位置：");
//	scanf("%d", &i);
//	deleteElem(&L, i);
//	printf("删除之后的顺序表为：");
//	print(L);
//	printf("删除之后顺序表的长度为：%d\n", getLen(L));
//	printf("\n");
//
//	getElemI(L, 1, &e);
//	printf("第一个元素为：%d\n" ,e );
//	getElemI(L, getLen(L), &e);
//	printf("最后一个元素为：%d\n", e);
//	printf("\n");
//
//	printf("请输入你要查看的元素的：");
//	scanf("%d", &e);
//	printf("元素%d位于线性表中的第%d个\n", e, getElemE(L, e));
//	printf("\n");
//
//	printf("请输入你要查看第几个元素：");
//	scanf("%d", &i);
//	getElemI(L, i, &e);
//	printf("第%d个元素为：%d\n",i, e);
//	printf("\n");
//
//	clearList(&L);
//	printf("元素的个数为%d\n", getLen(L));
//
//	printf("将两个有序表合并：\n");
//	SqList La = creatList();
//	SqList Lb = creatList();
//	inputElem(&La);
//	inputElem(&Lb);
//	SqList Lc; 
//	//这里Lc的各种初始化方法内部都完成好了
//	unionList(La, Lb,&Lc);
//	print(Lc);
//
//
int main() {
	SqList L = creatList();
	inputElem(&L);
	printf("排序之前为：");
	print(L);
	printf("\n");
	printf("----------直接插入排序---------\n");
	insertSort(&L);
	printf("排序之后为：");
	print(L);
	printf("----------希尔排序---------\n");
	shellSort(&L);
	printf("排序之后为：");
	print(L);
	printf("----------冒泡排序---------\n");
	bubbleSort(&L);
	printf("排序之后为：");
	print(L);
	printf("----------快速排序---------\n");
	quickSort(&L, 0, L.length - 1);
	printf("排序之后为：");
	print(L);
	printf("----------直接选择排序---------\n");
	selectionSort(&L);
	printf("排序之后为：");
	print(L);
	printf("----------堆排序---------\n");
	HeapSort(&L);
	printf("排序之后为：");
	print(L);
	return 0;
}
