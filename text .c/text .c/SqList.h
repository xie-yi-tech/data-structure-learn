#pragma once
#include <Stdio.h>
#include "head.h"
#include <stdlib.h>
#define LISTINIT_SIZE 100
#define LISTINCREMENT 10        

typedef struct {
	ElemType *elem;
	int length;
	int listsize;
} SqList;

//1.打印一个线性表
void print(SqList L) {
	for (int i = 0; i < L.length; i++) 
		printf("%d ", L.elem[i]);
	    printf("\n");
}
//2.线性表的的初始化
Status InitList(SqList* L) {
	L->elem = (ElemType*)malloc(sizeof(ElemType) * LISTINIT_SIZE);
	if (!L->elem) exit(OVERFLOW);
	L->length = 0;
	L->listsize = LISTINIT_SIZE;
	return OK;
}
//3.初始化一个线性表
SqList creatList() {
	SqList L;
	L.elem = (ElemType*)malloc(sizeof(ElemType) * LISTINIT_SIZE);
	if (!L.elem) exit(OVERFLOW);
	L.length = 0;
	L.listsize = LISTINIT_SIZE;
	return L;
}
//4.销毁线性表
Status destoryList(SqList* L) {
	//如果线性表存在，不是空的
	//不能直接free L，因为这样只是删除L这个指针，线性表还在
	if (L->elem) free(L->elem);
	return OK;
}
//5.清空线性表
void clearList(SqList* L) {
	printf("清空线性表\n");
	L->length = 0;
}
//6.求线性表的长度
int getLen(SqList L) {
	return L.length;
}
//7.判断线性表是否为空
Status isEmptyList(SqList L) {
	return L.length == 0;
}
//8.取第i个元素
Status getElemI(SqList L, int i, ElemType*e) {
	//用了&  那么方法调用出直接传递e  
	//用了*  方法调用出要传递地址&e
	//随机存取：想取存任意一个位置的元素都是可以的
	if (i<1 || i>L.length) return ERROR;
	*e = L.elem[i - 1];
	return OK;
}
//9.(按值查找）根据元素 返回序号
Status getElemE(SqList L, ElemType e) {
	for (int i = 0; i < L.length; i++) {
		//时间复杂度，和要查找的值有关，平均执行次数（1+2+3+4）/4=2.5 
		//平均查找长度：（1+2+3+4+...+n)/n=(n+1)/2 数量级O（n)
		if (L.elem[i] == e) return i + 1;
	}
	return ERROR;
}
//用while循环的方式
Status locateElem(SqList L, ElemType e) {
	int i = 0;
	while (i < L.length && L.elem[i] != e) i++;
	//循环结束之后，要么没有找到i为L.length,要么找到了
	if (i < L.length) return i + 1;
	return ERROR;
}
//10.插入一个元素(在第i个位置）插入元素e 可以插入在最后面
Status InsertList(SqList* L, int i, ElemType e) {
	//1,判断插入位置i是否合法
	if(i<1 || i>L->length + 1)  return ERROR;
	//2,判断线性表是否已满
	if(L->length == LISTINIT_SIZE) return ERROR;
	//3,把从最后一个元素 到 第i个元素都往后移动(包括第i个元素）
	//无论是插在最前，在后面还是中间都是没问题的
	for (int j = L->length - 1; j >= i-1; j--) {
		//时间复杂度，放在最后，无需移动 ，最快
		//放在最前，所有的都要移动，最慢
		//有n个元素，可以插入在n+1个位置都有可能插入元素
		//当i=n+1，移动0次
		//当i=n，移动1次
		// ...
		//当i=1，移动n次
		//平均移动次数  （0+1+。。。+n)/(n+1)=n/2
	    //去掉系数看数量级  O（n)
		L->elem[j + 1] = L->elem[j];
	}
	//4,开始插入
	L->elem[i - 1] = e;
	//5,增加length
	L->length++;
	return OK;
}
//11.删除一个元素，返回被修改的值
Status deleteElem(SqList*L, int i) {
	if (i<1 || i>L->length)  return ERROR;
	//将要删除的元素保留在e中
	//*e = L->elem[i - 1];
	for (int j = i; j < L->length; j++)
		//时间复杂度：删除第一个，移动n-1次
		//删除最后一个（第n个），移动0次
		//平均移动次数 （n-1）/2 O（n）
		L->elem[j - 1] = L->elem[j];
	L->length--;
	return OK;		
}
//12.给一个线性表添加元素
void inputElem(SqList* L) {
	int len=0 ;
	printf("请输入线性表的长度：");
	scanf("%d", &len);
	printf("请输入线性表的元素：");
	for (int i = 0; i < len; i++) {
		scanf("%d",&L->elem[i]);
	}
	L->length = len;

}
//13.有序表的合并
void unionList(SqList La, SqList Lb, SqList* Lc) {
	//1.用指针pa和pb分别指向两个顺序表的第一个元素
	ElemType* pa = La.elem;
	ElemType* pb = Lb.elem;
	//2.新表长度为两个表的长度之和
	Lc->length = La.length + Lb.length;
	//3.为新表Lc初始化一块内存空间
	Lc->elem= (ElemType*)malloc(sizeof(ElemType) * Lc->length);
	if (!Lc->elem) exit(1);
	//4.用pc指向新表的第一个元素
	ElemType* pc = Lc->elem;
	//5.定义指针指向La和Lb的最后一个元素
	ElemType* pa_last = La.elem+La.length-1;
	ElemType* pb_last = Lb.elem+Lb.length-1;
	//6.当两个表都是非空的时候，依次摘取两个表中值较小的节点
	//先添加元素，再移动指针
	while (pa <= pa_last && pb <= pb_last) {
		if (*pa <= *pb) *pc++ = *pa++;//把等于的情况也算进去
		else    *pc++ = *pb++;
	}
	//7.Lb到达了表尾，将La中的剩余元素添加到Lc中
	while(pa<=pa_last) *pc++ = *pa++;
	//8.La到达了表尾，将Lb中剩余的元素添加到Lc中
	while (pb <= pb_last) *pc++ = *pb++;
	//循环结束之后，pc指针移动到了后面的非自己的空间
	//时间复杂度和空间复杂度都是0(La和Lb的长度之和）
	//时间复杂度是看没有嵌套的循环的最大指向次数之和，
	//最坏情况：La中的所有元素都比Lb中的小，就要遍历La和Lb
}
//14.利用顺序表实现非稀疏多项式的计算
SqList add(SqList L1, SqList L2) {
	SqList LL = creatList();
	int min = getLen(L1) <= getLen(L2) ? getLen(L1) : getLen(L2);
	for (int i = 0; i < min; i++) {
		LL.elem[i] = L1.elem[i] + L2.elem[i];
	}
	//把剩下的元素照抄
	if (getLen(L1) < getLen(L2)) {
		for (int i = getLen(L1); i < getLen(L2); i++)
			LL.elem[i] = L2.elem[i];
	}
	else if(getLen(L2) < getLen(L1)) {
		for (int i = getLen(L2); i < getLen(L1); i++)
			LL.elem[i] = L1.elem[i];
	}
	int max= getLen(L1) >= getLen(L2) ? getLen(L1) : getLen(L2);
	LL.length = max;
	return LL;




}

//练习1：逆置部分元素
void test1() {
	//1.先初始化两个顺序表
	SqList La = creatList();
	SqList Lb = creatList();
	printf("-------------初始化线性表La----------");
	inputElem(&La);
	printf("-------------初始化线性表Lb----------");
	inputElem(&Lb);
	//2.定义首尾指针指向La的首尾元素
	int* p = La.elem;
	int* q =&La.elem[La.length - 1];
	//让p到合适的位置
	while (*p != Lb.elem[Lb.length - 1]) p++;
	//让q到合适的位置
	while (*q != Lb.elem[0]) p--;
	printf("%d %d", *p, *q);
	





}
