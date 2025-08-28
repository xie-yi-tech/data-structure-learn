#define _CRT_SECURE_NO_WARNINGS
#define MAXSIZE 100  //假设非零个数的最大值为 100//不可加；
#include "head.h"
//定义一个数组类型
typedef struct {
	int i; //非零元素的行下标(存储的是下标）
	int j; //非零元素的列下标
	ElemType e;
}Triple;
//定义一个 稀疏矩阵
typedef struct {
	Triple data[MAXSIZE + 1];  //非零元三元组表
	int mu, nu, tu;            //矩阵的行数，列数和非零元素的个数；用了这三个值就知道了 data数组的有效元素个数了
}TSMatrix;


TSMatrix input();
void print(TSMatrix M);
Status transMatrix(TSMatrix M, TSMatrix* T);
Status transMatrixfast(TSMatrix M, TSMatrix* T);
Status sum(TSMatrix M, TSMatrix T, TSMatrix* N);
int** toArray(TSMatrix M);
Status multiply(TSMatrix M, TSMatrix N, TSMatrix* T);
TSMatrix toTSMatrix(int arr[][NN], int m);
void test3();