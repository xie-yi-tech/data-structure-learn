#define _CRT_SECURE_NO_WARNINGS
#include "sort.h"
//1.直接插入排序
void insertSort(SqList* L) {
	//1.假设第一个元素是有序的，所以从第二个元素开始排序
	for (int i = 2; i <= L->length; i++) {
		if (L->elem[i] < L->elem[i - 1]) {//如果< 那就要移动元素，将r【i】插入有序子表
			L->elem[0] = L->elem[i];//复制为哨兵
			int j;
			for (j = i - 1; L->elem[j] > L->elem[0]; j--) {
				L->elem[j + 1] = L->elem[j];//记录后移
			}
			L->elem[j + 1] = L->elem[0];//插入到正确的位置上
		}
	}
}
//2.折半插入排序
void BiInsertSort(SqList* L) {
	for (int i = 2; i <= L->length; i++) {
		L->elem[0] = L->elem[i];//将当前元素存到哨兵的位置
		//采用二分查找查找插入的位置
		int low = 1; int high = i - 1;
		while (low <= high) {
			//等于的情况也算作小于的情况（才稳定）
			int mid = (high + low) / 2;
			if (L->elem[0] < L->elem[mid])  high = mid - 1;
			else low = mid + 1;
		}//循环结束之后，high+1就是要插入的位置
		//移动元素  
		for (int j = i - 1; j >= high + 1; j--) 
			L->elem[j + 1] = L->elem[j];
		//插入
		L->elem[high + 1] = L->elem[0];
	}
}
//3.冒泡排序
void bubbleSort(SqList* L) {
	//一共要执行L.length-1趟
	for (int i = 1; i <= L->length - 1; i++) {
		for (int j = 1; j <= L->length - i; j++) {
			if (L->elem[j] > L->elem[j + 1]) {
				//交换
				int temp = L->elem[j];
				L->elem[j] = L->elem[j + 1];
				L->elem[j + 1] = temp;
			}
		}
	}
}
//4.改进的冒泡排序
//如果有一趟一个没有元素发生了交换，说明此时已经排好序了
void bubbleSort2(SqList* L) {
	int flag = 1;//flag作为是否有交换的标记
	//一共要执行L.length-1趟
	for (int i = 1; i <= L->length - 1&&flag==1; i++) {
		for (int j = 1; j <= L->length - i; j++) {
			flag = 0;
			if (L->elem[j] > L->elem[j + 1]) {
				flag = 1;//若发生了交换，flag置为1，本趟没有交换那flag为0
				//交换
				int temp = L->elem[j];
				L->elem[j] = L->elem[j + 1];
				L->elem[j + 1] = temp;
			}
		}
	}
}
//5.快速排序
//定义一个函数将数一分为2并且将基准数放好，返回基准数下标
int partition(SqList* L, int low, int high) {
	//1.先将基准数放到下标为0的位置
	L->elem[0] = L->elem[low];
	while (low < high) {
		while (low < high && L->elem[high] >= L->elem[0]) --high;
		L->elem[low] = L->elem[high];
		while (low < high && L->elem[low] <= L->elem[0]) ++low;
		L->elem[high] = L->elem[low];
	}
	L->elem[low] = L->elem[0];
	return low;
}
void quickSort(SqList *L, int low, int high) {
	if (low < high) {//长度>1  只有一个元素就不用排序了 也是递归的出口
	int index = partition(L, low, high);//报错：不用加&
	//对低子表递归排序(你要传的是L的地址，这里L就表示L的地址，故不用加&
	quickSort(L, low, index - 1);
	//对高子表递归排序
	quickSort(L, index + 1, high);
	}
}
//6.简单选择排序
void selectSort(SqList* L) {
	//之前的思想是只要有更小的就放去第一个元素，现在是直接先用min存起来，最后再放过去
	//找到最小的元素放到第一个位置，再从后面的元素中找最小的放到第二个元素。。。
	//对每一个位置的元素都要考虑
	for (int i = 1; i <= L->length; i++) {
		int min = i;//将当前下标的元素记录为最小值
		for (int j = i + 1; j <= L->length; j++) {
			if (L->elem[j] < L->elem[min]) min = j;
		}//循环结束，找到了最小元素的下标min
		//如果不是第一个元素，就和第一个元素交换
		if (i != min) {//交换
			int temp = L->elem[min];
			L->elem[min] = L->elem[i];
			L->elem[i] = temp;
		}
		//此时i这个位置的元素已经确定了
	}
}
//7.希尔排序
void shellInsert(SqList* L, int dk) {
	//对顺序表进行一趟增量为dk的直接插入排序 dk为步长因子
	for (int i = 1 + dk; i <= L->length; i++) {//++是因为有很多组
		if (L->elem[i] < L->elem[i - dk]) {
			//说明这个数字要进行插入。
			L->elem[0] = L->elem[i];//先在下标0位置存储
			int j;
			for (j = i - dk; (j > 0) && (L->elem[j] > L->elem[0]); j = j - dk) {
				//j>0是因为当dk不为1时，一次走很长，超出哨兵，下标越界
				L->elem[j + dk] = L->elem[j];
			}//循环结束之后元素移动完毕
			//插入
			L->elem[j + dk] = L->elem[0];

		}
	}
}
void shellSort(SqList* L, int data[], int n) {
	//dk的值依次存在数组data[n]中
	//按照增量序列data[0]~data[n-1]对顺序表L作希尔排序
	for (int k = 0; k < n; k++) {
		//一趟增量为data[k]的插入排序
		shellInsert(L, data[k]);
	}
}
//8.直接确定dk的希尔排序
void shellSort2(SqList* L) {
	//用gap，gap不断除以二，最后会为1
	int dk = L->length / 2;
	while (dk > 0) {
		//循环进行间隔为dk的直接插入排序
		for (int i = 1 + dk; i <= L->length; i++) {//++是因为有很多组,不同的组交替进行，而不是一个组一个组来
			if (L->elem[i] < L->elem[i - dk]) {
				//说明这个数字要进行插入。
				L->elem[0] = L->elem[i];//先在下标0位置存储
				int j;
				for (j = i - dk; (j > 0) && (L->elem[j] > L->elem[0]); j = j - dk) {
					//j>0是因为当dk不为1时，一次走很长，超出哨兵，下标越界
					L->elem[j + dk] = L->elem[j];
				}//循环结束之后元素移动完毕
				//插入
				L->elem[j + dk] = L->elem[0];
			}
		}
		dk = dk / 2;
	}
}
//9.归并排序
void Merge(SqList* L, int low, int mid, int high) {
	//对一个分成了 两半有序的顺序表 归并成一个有序的
	//1.此时L的内容都转移到了 B中
	SqList B;
	B.length = L->length;
	B.elem = (int*)malloc(sizeof(int) * 20);
	if (!B.elem) exit(1);
	for (int i = low; i <= high; i++) {
		B.elem[i] = L->elem[i];
	}
	//用i j指向B中的前半段和后半段 用k指向
	//2.遍历两块都有的情况
	int i=low; 
	int j=mid+1;
	int k = low;//用于指向L
	while(i <= mid && j <= high){
		if (B.elem[i] >= B.elem[j]) 
		L->elem[k++] = B.elem[j++];
		else L->elem[k++] = B.elem[i++];
	}
	//3.把更长的那部分的剩余部分全部都添加过去
	while (i <= mid) L->elem[k++]=B.elem[i++];
	while (j <= high) L->elem[k++]=B.elem[j++];
}
void MergeSort(SqList* L, int low, int high) {
	if (low < high) {
		int mid = (low + high) / 2;
		MergeSort(L, low, mid);
		MergeSort(L, mid + 1, high);
		Merge(L, low, mid, high);
	}
}
