#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
#include "matrix.h"
#include "stdio.h"
#include "stdlib.h"//没有这个就会报一堆错
//二维数组的逻辑结构：
// 非线性结构（每一个元素由有两个前驱  两个后继 （行一个，列一个）
// 线性结构：该数组的每一个元素都是一个定长的线性表

//线性表是数组结构的一个特列（是一个一维的)
//数组结构又是线性表结构的扩展

//数组的抽象数据类型的定义ADT
//数组：一般数组元素的个数不变，且插入和删除比较少，所以一般都是采用顺序存储结构的方式存储数组
//数组是多维的，但是存储数据元素的内存单元的地址却是唯一的，如何将多维关系  映射到一维关系上面

//1.输入一个稀疏矩阵
TSMatrix input() {
	TSMatrix M;
	printf("请输入稀疏矩阵的行数：");
	scanf("%d", &M.mu);
	printf("请输入稀疏矩阵的列数：");
	scanf("%d", &M.nu);
	printf("请输入稀疏矩阵的非零元素个数：");
	scanf("%d", &M.tu);
	for (int i = 0; i < M.tu; i++) {
		printf("请输入第%d个非零元素的两个下标和数值：", i + 1);
		scanf("%d %d %d", &M.data[i].i, &M.data[i].j, &M.data[i].e);
	}
	//到这里全都初始化好了
	return M;
}
//2,输出一个稀疏矩阵
void print(TSMatrix M) {
	int k = 0;//定义一个计数器
	for (int i = 0; i < M.mu; i++) {
		for (int j = 0; j < M.nu; j++) {
			//如果i 和j 到了三元组表的数字那里，就要打印数值
			if (i == M.data[k].i && j == M.data[k].j) {
				printf("%d ", M.data[k].e);
				k++;//因为三元组表是有序的，会依次往后找
			}
			else printf("0 ");
		}
		printf("\n");
	}

}
//3.转置
Status transMatrix(TSMatrix M, TSMatrix *T) {
	//把M转置之后的结果存到 T里面去
	T->mu = M.nu;
	T->nu = M.mu;
	T->tu = M.tu;
	if (M.tu) {//有元素的情况下 才可以转置
		//遍历M 找下标为0,1,2...的元素 
		int q = 0;//定义一个指针指向T的下标
		for (int col = 0; col < M.nu; col++) {//下标为col的列
			for (int p = 0; p < M.tu; p++) {//定义一个指针指向M的下标
				if (M.data[p].j == col) {
					T->data[q].i = M.data[p].j;
					T->data[q].j = M.data[p].i;
					T->data[q].e = M.data[p].e;
					q++;
				}
			}
			//此时表示扫描完了M一遍
		}
	}
	return OK;
}
//4.快速转置法
Status transMatrixfast(TSMatrix M, TSMatrix* T){
//一遍遍历就可以确定存储的位置
// 更改T的风向标
	T->mu = M.nu;
	T->nu = M.mu;
	T->tu = M.tu;
// 更改data数组
	//1.定义一个num数组存储每一列的元素的个数
	int num[20] = { 0 };//一共有M.nu个元素
	//遍历三元组表M
	for (int i = 0; i < M.tu; i++) {
		++num[M.data[i].j];
	}
	//2.定义一个数组存储每一列元素的  第一个非0元素 要存储的下标
	int pos[20] = { 0 };//一共有M.nu个元素
	pos[0] = 0;//第0列的第一个元素 的下标 一定是 0
	for (int i = 1; i < M.nu; i++) {
		pos[i] = pos[i - 1] + num[i - 1];
	}
	//3.遍历一遍M的三元组表，依照pos数组 存放在相应的位置
	for (int i = 0; i < M.tu; i++) {
		//获取到每一个三元组的右下标
		int right = M.data[i].j;
		//获取到这个元素应该存入的位置
		int position = pos[right];
		//把数据赋值到另一个三元组中
		 T->data[position].j=M.data[i].i;
		 T->data[position].i=M.data[i].j;
		 T->data[position].e=M.data[i].e;
		 //把存储位置自增
		 pos[right]++;
	}
	return OK;
}
//5.矩阵的加法
Status sum(TSMatrix M, TSMatrix T, TSMatrix* N) {
	//1.排除异常//行数和列数相等才能定加法
	if (M.mu != T.mu || M.nu != T.nu) return ERROR;
	//2.定义三个指针分别指向三个data数组
	int p = 0;
	int q = 0;
	int k = 0;
	//3.初始化好N的风向标
	N->mu = M.mu;
	N->nu = M.nu;
	//4.开始拼接公共部分
	while (p < M.tu && q < T.tu) {
		if ((M.data[p].i > T.data[q].i) || (M.data[p].i == T.data[q].i && M.data[p].j > T.data[q].j)) {//看重T
			N->data[k].i = T.data[q].i;
			N->data[k].j = T.data[q].j;
			N->data[k].e = T.data[q].e;
			q++;
			k++;
		}
		else if ((M.data[p].i < T.data[q].i) || (M.data[p].i == T.data[q].i && M.data[p].j < T.data[q].j)) {//看重M
			N->data[k].i = M.data[p].i;
			N->data[k].j = M.data[p].j;
			N->data[k].e = M.data[p].e;
			p++;
			k++;
		}
		else if (M.data[p].i == T.data[q].i && M.data[p].j == T.data[q].j) {
			//看加起来是不是0
			if (M.data[p].e + T.data[q].e == 0) {
				p++; q++;//（k不动）因为三元组表放的是非0元素
			}
			else {
				N->data[k].i = T.data[q].i;
				N->data[k].j = T.data[q].j;
				N->data[k].e = T.data[q].e+M.data[p].e;
				p++; q++; k++;
			}
		}
	}
	//5.循环结束之后，公共部分拼接完毕,拼接尾巴
	while (p < M.tu) {
		N->data[k].i = M.data[p].i;
		N->data[k].j = M.data[p].j;
		N->data[k].e = M.data[p].e;
		p++;
		k++;
	}
	while (q < T.tu) {
		N->data[k].i = T.data[q].i;
		N->data[k].j = T.data[q].j;
		N->data[k].e = T.data[q].e ;
		 q++; k++;
	}
//非零元素的个数
	N->tu = k;
	return OK;
}
//6.把一个三元组转化为一个矩阵
int** toArray(TSMatrix M) {
	//动态分配内存
	//为行指针数组分配内存
	int** arr = (int**)malloc(M.mu * sizeof(int*));
	if (arr == NULL) exit(1);
	//为每一行分配列空间
	for (int i = 0; i < M.mu; i++) {
		arr[i] = (int*)malloc(M.nu * sizeof(int));
		if (arr[i] == NULL)  exit(1);
	}
	//给数组都初始化为0
	for (int i = 0; i < M.mu; i++) {
		for (int j = 0; j < M.nu; j++) {
			arr[i][j] = 0;
		}
	}
	//现在就获得了一个全为0 的矩阵了
	int k = 0;//指向三元组的下标
	for (int i = 0; i < M.mu; i++) {
		for (int j = 0; j < M.nu; j++) {
			if (M.data[k].i == i && M.data[k].j == j) {
				arr[i][j]= M.data[k].e;
				k++;
			}
		}
	}
	return arr;
}
//7.把一个稀疏矩阵转化为一个三元组表N
TSMatrix toTSMatrix(int arr[][NN],int m) {
	//在使用二维数组名作为函数参数的时候，确实需要知道列数，但是行数可以通过额外的参数传递给函数
	//注意数组的列数一定是一个定死了的
	TSMatrix T;
	int k = 0;//定义一个T.data数组的下标
	printf("打印传入的数组：\n");
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < NN; j++) {
			printf("%d ", arr[i][j]);
		}
		printf("\n");
	}
	//遍历二维数组,遇到了不为0的元素就添加到三元组中(初始化T.data)
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < NN; j++) {
			if (arr[i][j] != 0) {
				T.data[k].i = i;
				T.data[k].j = j;
				T.data[k].e = arr[i][j];
				k++;
			}
		}
	}
	//初始化其他风向标
	T.mu = m;
	T.nu = NN;
	T.tu = k;
	//返回这个三元组
	return T;
}
//7.稀疏矩阵的乘法
Status multiply(TSMatrix M, TSMatrix N, TSMatrix* T) {
	//1.先排除错误(矩阵相乘要满足的条件）
	if (M.nu != M.mu) return ERROR;
	//2.把两个三元组变成矩阵
	int** m = toArray(M);
	int** n = toArray(N);
	//3.利用三重循环
	int p = 0;//指向T的data
	for (int i = 0; i < M.mu; i++) {
		for (int j = 0; j < N.nu; j++) {
			int sum = 0;
			for (int k = 0; k < M.nu; k++) {
				sum += m[i][k] * n[k][j];
				//把加好了的数据放入到新的矩阵中
				//c[i][j] = sum;
			}
			if (sum != 0) {//三元组只放非0元素
				T->data[p].i = i;
				T->data[p].j = j;
				T->data[p].e = sum;
				p++;
			}
		}
	}
	//4.初始化T的其他风向标
	T->mu = M.mu;
	T->nu = N.nu;
	T->tu = p;
	return OK;
}



//练习第三题
//给定一个N* N的矩阵matrix, 在此矩阵中, 只有0和1两种值, 返回边框全是1
//的最大正方形的边长长度。如图给定的矩阵中, 边框全是1的最大正方形的大小
//是4 * 4，返回4。
void test3() {
	//思路：选取矩阵中的每一个点，这个点作为正方形的右下角，可以有多少个正方形，然后看里面正方形的边长都是1的情况
	////1.给定矩阵
	//printf("请输入给定N*N矩阵：\n");
	//TSMatrix T = input();
	////2.把这个三元组表转化为一个矩阵
	//int** arr=toArray(T);
	
	//1.直接输入矩阵
	int n=0;
	printf("请输入方阵的维数：");
	scanf("%d", &n);
	printf("请输入这个方阵：\n");
	//int arr[n][n]; 不能使用变长数组
	//动态分配内存
	int** arr = (int**)malloc(sizeof(int*));
	for (int i = 0; i < n; i++) arr[i] = (int*)malloc(n * sizeof(int));
	//2.输入数组元素
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			scanf("%d", &arr[i][j]);
		}
	}
	//3.定义一个变量接收最后的结果
	int result = 0;
	//4.遍历二维数组，获取每一个可能的顶点（顶点要向外衍生最后一行 和最后一列，才可以取到所有的矩形
	for (int i = 0; i <=n; i++) {   //T.mu
		for (int j = 0; j <= n; j++) { //T.nu
			//顶点的左上角的点arr[i-1][j-1]
			//枚举边长，从1到所有可能的情况
			for (int border = 1;border<=(i<j?i:j); border++) {
				//错误原因：border<=i<j?i:j;没有打括号，层次不同
				//用4个for循环验证每一个边长为border正方形的四条边是不是都是1
				int flag = OK;
				//1.先检查最后一行
				for (int col = j - 1 - (border - 1); col <= j - 1; col++) {
					//报错原因：没有打括号
					if (arr[i - 1][col] == 0) flag = ERROR;
				}

				//2.检查第一行
				for (int col = j - 1 - (border - 1); col <= j - 1; col++) {
					if (arr[i - 1-border+1][col] == 0) flag = ERROR;
					//报错原因：写的是-1 不是+1
				}
				//3.检查第一列
				for (int row = i - 1 - (border - 1); row <= i - 1; row++) {
					if (arr[row][j - 1 - border + 1] == 0) flag = ERROR;

				}
				//4.检查最后一列
				for (int row = i - 1 - (border - 1); row <= i - 1; row++) {
					if (arr[row][j - 1] == 0) flag = ERROR;
				}
				//5.再对结果进行判断(要更大的才能赋值）
				if (flag) result = border > result ? border : result;
				
			}
		}
	}
	//5.循环结束之后，所有的矩形都判断完毕，打印结果
	printf("最大的矩形的边长为：%d", result);
}