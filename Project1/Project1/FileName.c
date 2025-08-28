#include <stdio.h>
#include <string.h>
//int main()
//{
////求一个字符串的长度
//	char arr[7] = "abcdef";
//	int len = strlen("abcdef");
//	printf("%d\n", len);
//	return 0;
//}
////定义一个方法求字符串的长度
//int getlen(char* str) {
//	int count = 0;
//	while (*str != '\0') {
//		str++;
//		count++;
//	}
//	return count;
//}
////方法二：指针--指针
////得到指针之间的元素的个数
//int getlen2(char* str) {
//	char* start = str;
//	while (*str != '\0') str++;
//	//循环结束之后str指向了\0
//	return str - start;
//}

//给一个数组初始化为0
//int main() {
//	int arr[MAX];
//	for (int* p = &arr[MAX]; p > &arr[0];) {
//		*--p = 0;
//     }
//
//	//简化后的代码为：
//	//到时候 p会在arr[0] 前面那个元素 
//	for (int* p = *arr[MAX - 1]; p >= &arr[0]; p--) {
//		*p = 0;
//     }
//	//但是简化后的代码在标准里面可能不行
//	//标准规定：数组内的元素的指针只允许和最后一个元素的后面那个内存位置的指针比较，
//	//但是不允许与第一个元素之前的那个内存位置的指针比较
//	return 0;
//}

////指针和数组的关系：通过指针来访问数组
//int main() {
//	int arr[10] = { 0 };
//	int* p = arr;
//	int size = sizeof(arr) / sizeof(arr[0]);
//	for (int i = 0; i < size; i++) {
//		printf("%d", *(p + i));
//		printf("%p %p", &arr[i], p + i);
//	}
//	//访问数组元素arr[i] 编译器的本质上就是 *（arr+i)
//
//	//把数组当作形参
//	test(arr, 10);
//	return 0;
//}
//void test(int* p, int size) {
//	//相当与把一整个数组给传过来了
//	for (int i = 0; i < size; i++) {
//		printf("%d", *(p + i));
//	}
//}
////形参也可以是一个数组
////void test(int arr[], int size) 

//int main() {
//	//二级指针
//	//二级指针变量是用来存放 一级指针变量 的地址
//	int a = 10;
//	int* p = &a;//一级指针变量，一次解引用就可以找到a
//	int** pp = &p;//pp是一个二级指针变量
//	//类型为int** 最后一个*说明pp是一个指针，int*说明pp指针所指向的类型是int*
//	**pp == a;//*pp是p *p是a
//	return 0;
//}

////指针数组：存放指针的数组
////int* arr = { &a,&b,&c };每一个元素的类型为int*
//int main() {
//	//打印一个二维数组
//	int arr[2][3] = { 1,2,3,4,5,6 };
//	for (int i = 0; i < 2; i++) {
//		for (int j = 0; j < 3; j++) {
//			printf("%d ", arr[i][j]);
//		}
//		printf("\n");
//	}
//	//用指针数组模拟一个二维数组
//	int arr1[3] = { 1,2,3 };
//	int arr2[3] = { 4,5,6 };
//	int* parr[] = {arr1,arr2};//首元素的地址
//	for (int i = 0; i < 2; i++) {
//		//获取到了每一行
//		for (int j = 0; j < 3; j++) {
//			//获取到了每一行的 每一个元素
//			printf("%d ", parr[i][j]);
//		}
//		printf("\n");
//	}
//	return 0;
//}


