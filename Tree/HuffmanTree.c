#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
#include "stdio.h"
#include "stdlib.h"
#include "HuffmanTree.h"



//1.构造哈夫曼树（哈夫曼算法）
//没有元素，单纯由权值构成的一棵树
HuffmanTree creatHaffmanTree( int n) {
	//1.n表示带权值的元素个数
	if (n < 1) return NULL;
	//2.创建一个元素个数为2n-1的数组（使用malloc动态分配）(长度为2n）
	int length = 2 * n;
	HuffmanTree arr = (HuffmanTree)malloc(length * sizeof(HTNode)); //0号单元未用，下标从1 用到2n-1
	if (arr == NULL) exit(0);
	//3.将2n-1个元素的 lch，rch，parent，weight置为0
	for (int i = 1; i <length; i++) {
		arr[i].lch = 0;
		arr[i].rch = 0;
		arr[i].parent = 0;
		arr[i].weight = 0;
	}
	//4.输入前n个元素的weight值
	printf("请依次输入这%d个元素的weight值：",n);
	for (int i = 1; i <= n; i++) scanf("%d", &arr[i].weight);
	//为什么我刚用的是 %d空格  就会可以一直输入

	//初始化完毕，现在开始建立哈夫曼树
	//5.合并生成n-1个节点
	for (int i = n + 1; i <= 2 * n-1; i++) {

		//6.在arr数组中选两个 parent为0的weight 最小和次小的元素
		int min1 = 0;//不能设置为1 因为这样子的话当下标1有parent的时候 min还是为1，是这个最小的,如果第一个输入的数是最小的，那min会永远是1
		int min2 = 0;//用于记录 两个最小权重 的下标(0下标没有被用）
		int minweight1 = 100;//初始化为一个最大可能的整数值
		int minweight2 = 100;
		//找最小值的范围搞错了，应该是到i-1 而不是到n
			for (int j = 1; j <= i-1; j++) {
				if (arr[j].parent == 0) {
					if (arr[j].weight < minweight1) {
						minweight1 = arr[j].weight;
						min1 = j;
					}
				}
			}
			for (int j = 1; j <= i-1; j++) {
				if ( arr[j].parent==0&&j != min1) {//去掉最小的  //为什么arr[j].parent放在后面会报错
					if (arr[j].weight < minweight2) {
						minweight2 = arr[j].weight;
						min2 = j;
					}
				}
		    }
		//7.安置好 左右孩子节点和 双亲结点
		arr[min1].parent = i;
		arr[min2].parent = i;
		arr[i].lch=min1;//左孩子存  的是 下标
		arr[i].rch=min2;
		//8.将i的权值设置为 左右孩子权值之和
		arr[i].weight = arr[min1].weight + arr[min2].weight;
	}
	//9.循环结束之后整个数组都创建好了，就相当于形成了一个哈夫曼树
	return arr;
}
//2.显示一颗哈夫曼树
void print(HuffmanTree HT,int n) {
	//传入的是一个指向数组的指针,约等于数组名
	for (int i = 1; i <= n; i++) {
		printf("当前结点的权重为 %d ，他的双亲结点的权重为：%d\n", HT[i].weight, HT[HT[i].parent].weight);
	}
}
//3,求哈夫曼编码
void creatHuffmanCode(HuffmanTree HT, int n, char* code[]) {
	//从叶子结点到根结点 逆向求每个字符的哈夫曼编码，存在数组code中
	//1.创建一个n个字符的编码的数组
	for (int i = 1; i <= n; i++) code[i] = NULL;
	//2.创建一个临时存放编码的数组空间
	char* temp = (char*)malloc(sizeof(char) * n);
	if (temp == NULL) exit(1);
	//3，添加结束表示标志
	temp[n - 1] = '\0';
	//4.逐个字符求哈夫曼编码
	for (int i = 1; i <= n; i++) {
		int current = i;
		int n = HT[i].parent;
		char* p = &temp[n - 2];
		while (n != 0) {//从叶子节点开始往上回溯，直到根节点
			if (HT[n].lch == i) { //如果是左孩子
				*p = '0'; p--;
			}
			else {
				*p = '1'; p--;
			}
			current = n;
			n = HT[current].parent;
		}//循环结束之后temp数组创建好了
		//5.把所求的编码 从temp数组中放到 code数组当前行中
		code[i] = *(p + 1);
	}
	//6.释放临时空间
	free(temp);
	//7.显示哈夫曼编码
	for (int i = 1; i <= n; i++) {
		printf("第%d个元素的权值为%d，它的编码为%s", i, HT[i].weight, code[i]);
	}
}

