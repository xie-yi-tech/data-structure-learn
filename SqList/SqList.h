#define _CRT_SECURE_NO_WARNINGS
#include <Stdio.h>
#include "head.h"
#include <stdlib.h>
#define LISTINIT_SIZE 100
#define LISTINCREMENT 10        

typedef struct {
	ElemType* elem;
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
Status getElemI(SqList L, int i, ElemType* e) {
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
	if (i<1 || i>L->length + 1)  return ERROR;
	//2,判断线性表是否已满
	if (L->length == LISTINIT_SIZE) return ERROR;
	//3,把从最后一个元素 到 第i个元素都往后移动(包括第i个元素）
	//无论是插在最前，在后面还是中间都是没问题的
	for (int j = L->length - 1; j >= i - 1; j--) {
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
Status deleteElem(SqList* L, int i) {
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
	int len = 0;
	printf("请输入线性表的长度：");
	scanf("%d", &len);
	printf("请输入线性表的元素：");
	for (int i = 0; i < len; i++) {
		scanf("%d", &L->elem[i]);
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
	Lc->elem = (ElemType*)malloc(sizeof(ElemType) * Lc->length);
	if (!Lc->elem) exit(1);
	//4.用pc指向新表的第一个元素
	ElemType* pc = Lc->elem;
	//5.定义指针指向La和Lb的最后一个元素
	ElemType* pa_last = La.elem + La.length - 1;
	ElemType* pb_last = Lb.elem + Lb.length - 1;
	//6.当两个表都是非空的时候，依次摘取两个表中值较小的节点
	//先添加元素，再移动指针
	while (pa <= pa_last && pb <= pb_last) {
		if (*pa <= *pb) *pc++ = *pa++;//把等于的情况也算进去
		else    *pc++ = *pb++;
	}
	//7.Lb到达了表尾，将La中的剩余元素添加到Lc中
	while (pa <= pa_last) *pc++ = *pa++;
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
	else if (getLen(L2) < getLen(L1)) {
		for (int i = getLen(L2); i < getLen(L1); i++)
			LL.elem[i] = L1.elem[i];
	}
	int max = getLen(L1) >= getLen(L2) ? getLen(L1) : getLen(L2);
	LL.length = max;
	return LL;


}

//练习1：逆置部分元素
void test1() {
	/*实例：
		La：[1 2 3 4 5 6 7 8 9]
		Lb: [6, 5, 4] ;
	    逆置：La中的部分元素，就有[1 2 3 6 5 4 7 8 9]*/
	//1.先初始化两个顺序表
	SqList La = creatList();
	SqList Lb = creatList();
	printf("-------------初始化线性表La----------\n");
	inputElem(&La);
	printf("-------------初始化线性表Lb----------\n");
	inputElem(&Lb);
	//2.定义首尾指针指向La的首尾元素
	int* p = La.elem;
	int* q = &La.elem[La.length - 1];
	//让p到合适的位置
	while (*p != Lb.elem[Lb.length - 1]) p++;
	//让q到合适的位置
	while (*q != Lb.elem[0]) q--;
	//3.把p q所指向的元素互换
	while (p < q) {
		int temp = *p;
		*p = *q;
		*q = temp;
		p++;
		q--;
	}
	//4.循环结束之后，打印La顺序表
	print(La);
}
//练习2：
void test2() {
//1.初始化三个线性表
	SqList A = creatList();
	SqList B = creatList();
	SqList C = creatList();
	SqList result = creatList();
	printf("-------------初始化线性表A----------\n");
	inputElem(&A);
	printf("-------------初始化线性表B----------\n");
	inputElem(&B);
	printf("-------------初始化线性表C----------\n");
	inputElem(&C);
//2.定义三个指针分别指向顺序表的第一个元素
	ElemType* p = A.elem;
	ElemType* q = B.elem;
	ElemType* k = C.elem;
//3.利用while循环将三个指针指向相同元素
	while((p<=&A.elem[A.length-1])&&(q<=&B.elem[B.length-1])&&(k<=&C.elem[C.length-1])){
		//当三个指针都还指有元素的时候
		if ((*p == *q)&&(*q== *k)) {
		 if(result.elem[getLen(result)-1]!=*p)	
		 InsertList(&result, getLen(result) + 1, *p);//去重
		 p++; q++; k++;
		}
		if (*p < *q || *p < *k) p++;
		if (*q < *p || *q < *k) q++;
		if (*k < *p || *k < *q) k++;
    }
//4.再把A顺序表的所有数据 赋值为result的数据
	A.elem = result.elem;
	A.length = result.length;
//5.打印A
	print(A);
}

//排序
//1.直接插入排序
void insertSort(SqList* L) {
	for (int i = 1; i < L->length; i++) {
		int temp = L->elem[i];//保存当前元素
		int j = i - 1;
		//将比temp大的元素向后移一位
		while (j >= 0 && L->elem[j] > temp) {
			L->elem[j + 1] = L->elem[j];
			j--;
		}
		//将temp插入到正确的位置
		L->elem[j + 1] = temp;
	}
}
//2.希尔排序
void shellSort(SqList* L) {
	//首先确定初始间隔gap，然后在每个间隔内进行直接插入排序，每次循环之后，将间隔缩小一半，直到间隔为1
	int gap = L->length / 2;//初始间隔
	while (gap > 0) {
		for (int i = gap; i < L->length; i++) {
			int temp = L->elem[i];//保存当前元素
			int j = i - gap;
			//将比temp大的元素向后移动gap位
			while (j >= 0 && L->elem[j] > temp) {
				L->elem[j + gap] = L->elem[j];
				j -= gap;
			}
			//将temp插入到正确的位置上
			L->elem[j + gap] = temp;
		}
		gap /= 2;//缩小间隔
	}
}
//3.冒泡排序
void bubbleSort(SqList* L) {
	//bubbleSort函数实现了冒泡排序的算法。外循环控制遍历的次数，内循环负责比较和交换相邻的元素。每次内循环结束之后，最大的元素都会被冒泡到数组的末尾。
	for (int i = 0; i < L->length-1; i++) {
		for (int j = 0; j < L->length-1-i; j++) {
			if (L->elem[j] > L->elem[j + 1]) {
				//交换相邻的两个元素
				int temp = L->elem[j];
				L->elem[j] = L->elem[j + 1];
				L->elem[j + 1] = temp;
			}
		}
	}
}
//4.快速排序
//（1）交换两个元素
void swap(int* a, int* b) {
	int temp = *a;
	*a = *b;
	*b = temp;
}
//（2）分区函数
//Partition函数根据基准元素将数组分成两部分，小于基准元素的放在左边，大于基准元素的放在右边，并返回基准元素的位置。
int partition(SqList* L, int low, int high) {
	int pivot = L->elem[low];//选择第一个元素作为基准
	while (low < high) {
		while (low < high && L->elem[high] >= pivot) high--;
		if (low < high) L->elem[low++] = L->elem[high];
		while (low < high && L->elem[low] <= pivot) low++;
		if (low < high) L->elem[high--] = L->elem[low];
	}
	L->elem[low] = pivot;//将基准元素放到正确的位置
	return low;//返回基准元素的位置
}
//（3）快速排序函数
//QuickSort函数递归地对数组进行快速排序。
void quickSort(SqList* L, int low, int high) {
	if (low < high) {
		int pivotIndex = partition(L, low, high);//获取基准元素的位置
		quickSort(L, low, pivotIndex - 1);//对基准元素左边的子数组快速排序
		quickSort(L, pivotIndex+1,high);//对基准元素右边的子数组快速排序
	}
}
//5.直接选择排序
void selectionSort(SqList* L) {
	//外层循环遍历每一个元素，内层循环查找剩余未排序部分的最小元素，并记录其索引。如果找到的最小元素不是当前元素，则交换他们的位置。
	for (int i = 0; i < L->length - 1; i++) {
		int minIndex = i;//假设当前索引为最小值索引
		for (int j = i + 1; j < L->length; j++) {
			if (L->elem[j] < L->elem[minIndex]) {
				minIndex = j;//更新最小值索引
			}
		}
		if (minIndex != i) {
			swap(&L->elem[i], &L->elem[minIndex]);//交换当前元素与找到的最小元素
		}
	}
}
//6.堆排序
//调整堆
void Heapify(SqList* L, int n, int i) {
	//Heapify函数用于调整堆，使其满足最大堆的性质。它通过递归的方式，确保以某个结点为根的子树满足最大堆的性质
	int largest = i;//初始化最大值为根
	int left = 2 * i + 1;//左子结点
	int right = 2 * i + 2;//右子结点
	 //如果左子节点大于根节点
	if (left<n && L->elem[left]>L->elem[largest]) largest = left;
	//如果右子结点大于目前的最大结点
	if (right<n && L->elem[right]>L->elem[largest]) largest = right;
	//如果最大值不是根节点，就交换他们
	if (largest != i) {
		swap(&L->elem[i], &L->elem[largest]);
		//递归的调整受影响的子堆
		Heapify(L, n, largest);
	}
}
//堆排序函数
void HeapSort(SqList* L) {
	//HeapSort函数实现了堆排序的算法，首先构建最大堆，然后逐个将堆顶元素（最大值）与堆的最后一个元素交换，并调整剩余部分为最大堆，直到整个序列有序
	//构建最大堆
	for (int i = L->length / 2 - 1; i >= 0; i--) Heapify(L, L->length,i);
	//一个个从堆顶取出元素
	for (int i = L->length - 1; i > 0; i--) {
		//移动当前根到末尾
		swap(&L->elem[0], &L->elem[i]);
		//调整减少的堆
		Heapify(L, i, 0);
	}
}
//7.归并排序
// 合并两个有序数组
//Merge函数用于合并两个有序的子数组。它创建临时数组来存储左右两部分的数据，然后按顺序合并到原数组中。
void Merge(int arr[], int left, int mid, int right) {
	int n1 = mid - left + 1;
	int n2 = right - mid;
	int* L = (int*)malloc(n1 * sizeof(int));
	int* R = (int*)malloc(n2 * sizeof(int));

	for (int i = 0; i < n1; i++) {
		L[i] = arr[left + i];
	}
	for (int j = 0; j < n2; j++) {
		R[j] = arr[mid + 1 + j];
	}

	int i = 0, j = 0, k = left;
	while (i < n1 && j < n2) {
		if (L[i] <= R[j]) {
			arr[k++] = L[i++];
		}
		else {
			arr[k++] = R[j++];
		}
	}

	while (i < n1) {
		arr[k++] = L[i++];
	}
	while (j < n2) {
		arr[k++] = R[j++];
	}

	free(L);
	free(R);
}
// 归并排序函数
//MergeSort函数实现了归并排序算法。它通过递归地将数组分成两半，分别排序，然后合并两个有序的子数组。
void MergeSort(int arr[], int left, int right) {
	if (left < right) {
		int mid = left + (right - left) / 2;
		MergeSort(arr, left, mid);
		MergeSort(arr, mid + 1, right);
		Merge(arr, left, mid, right);
	}
}