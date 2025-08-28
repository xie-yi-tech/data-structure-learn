#define _CRT_SECURE_NO_WARNINGS
#include "stdio.h"
#include "stdlib.h"

typedef int Status;
#define keyType int
#define InfoType int

typedef struct {
	int length;
	int* elem;
}SqList;

//二叉排序树的存储结构
typedef struct {
	keyType key;//关键字域
	InfoType otherType;//其他数据域
}ElemType;

typedef struct BSTNode {
	ElemType data;  //数据域
	struct BSTNode* lchild, * rchild;//左右孩子指针
}STNode, * BSTree;
