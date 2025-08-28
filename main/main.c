#define _CRT_SECURE_NO_WARNINGS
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

//定义一个结构体
//一个类型是不占用存储空间的
struct people
{
	char name[20];
	char sex[5];//男 女，保密（一个汉字占用两个字符，再加上\0 所以是5
	int high;
}p1,p2;//p1和p2是两个全局的结构体变量

struct student 
{
	struct people p;
	float f;
};
////传递一个地址
//void print1(struct student* s) {
//	printf("%s %s %d %f\n", s->p.name, s->p.sex, s->p.high, s->f);
//}
////传递一个变量
//void print2(struct student s) {
//	printf("%s %s %d %f\n", s.p.name, s.p.sex, s.p.high, s.f);
//}
//int main(){
//	//结构体的初始化
//	struct people p3 = {"zhangsan","nan",12};
//	//结构体变量的创建。会占用存储空间
//
//	//浮点数在内存中不能精确保存
//	struct student s = { {"zhangsan","nan",12} ,3.3f };
//	print1(&s);
//	//只是在栈内存中创建了 一个存放地址的变量，用于存放地址，指向原结构体，也就占用了4/8个字节的空间，
//	print2(s);
//	//在栈中创建了一个结构体s的副本，非常浪费空间
//	return 0;
//}
//位操作符：&
//逻辑操作符：&& || ！

////运算结果题:
//int main() {
//	int a, b, c;
//	a = 5; 
//	c = ++a;//c=6  a=6
//	b = ++c, c++, ++a, a++;//一个逗号表达式，从左往右依次计算 b=++c是一项，因为逗号表达式的优先级最低，比赋值低
//	//b=7 c=7 c=8 a=7 a=8
//	b += a++ + c;//b=7+8+8=23 a=8+1=9  //先取出a的值做运算，再自增
//	printf("%d %d %d", a, b, c);//9 23 8
//}

//写一个函数用于返回参数二进制中1的个数：
int count(int n) {
	//但是当n是一个复数的时候，方法的返回结果一直都是0，一直都不会等于1
	//在c语言中，取余的运算符号取决于左操作数的符号
	int count = 0;
	while (n) {
		if (n % 2 == 1) count++;//获取到二进制的每一位  再判断
		n /= 2;
	}
	return count;
}
//改进：
//此时符号不会被认为是一个负号，会认为是一个非常大的正数
//-1
//原码：10000000 00000000 00000000 00000001
//反码：11111111 11111111 11111111 11111110
//补码：11111111 11111111 11111111 11111111
int count_(unsigned int n) {
	int count = 0;
	while (n) {
		if (n % 2 == 1) count++;
		n /= 2;
	}
	return count;
}
//方法二：
//  1 0 1
//& 0 0 1
//  0 0 1
int count2(int n) {
	int count = 0;
	for (int i = 0; i < 32; i++) {
		if (((n >> i) & 1) == 1) count++;
		//把n的二进制向右移动i位之后 &1表示取最后一位
	}
	return count;
}
//方法3：
//n=n&(n-1)
//111 n
//110 n-1
//110 n=n&(n-1)
//101 n-1
//100 n=n&(n-1)
//011 n-1
//000 n=n&(n-1)
// 
//规律：每&一次n-1 就去掉了一个1
int count3(int n) {
	int count = 0;
	while (n) {
		n = n & (n - 1);
		count++;
	}
	return count;
}

//判断一个数是不是2的n次方
//2的1次方
//10
//2的2次方
//100
//2的3次方
//1000
//if(n&(n-1)==0)

//定义一个方法判断 两个数字中，他们的二进制有几位不同
int countDif(int n, int m) {
	int count = 0;
	for (int i = 0; i < 32; i++) {
		if (((m >> i) & 1) != ((n >> i)&1)) count++;
	}
	return count;
}
//方法二：异或，相同位0，相异为1
int countDif2(int n, int m) {
	int count = 0;
	int result = m ^ n;
	//再统计一下result里面有几个1
	while (result) {
		result = result & (result - 1);
		count++;
	}
	return count;
}
//获取一个整数的二进制序列的奇数位和偶数位，并分别打印出二进制序列
void get(int n) {
//奇数位：
	for (int i = 30; i >= 0; i -= 2) {
		printf("%d", (n >> i) & 1);
	}
	printf("\n");
//偶数位：
	for (int i = 31; i >= 1; i -= 2) {
		printf("%d", (n >> i) & 1);
	}
}

//全局变量，静态变量都是放在静态区的
//全局变量，静态变量不初始化的时候，会有默认初始化值
//局部变量，放在栈中，不初始化的时候，默认值是随机的

//判断下面的输出结果
//int i;
//int main() {
//	i--;//-1
//	//sizeof这个操作符计算的返回结果是无符号整型的
//	if (i > sizeof(i))//-1>4 ---会自动提升
//		//-1的补码：1111111111111111111111111
//		//当为一个无符号整型的时候是  2^32-1，比4大
//		printf("<");
//	else
//		printf(">");
//	//最终输出<
//	return 0;
//}
//为什么：因为int 在遇到了更高级的 无符号整型的时候，会自动转化为无符号整型，只有相同类型才会参与比较


//输入一个行数，输出一个用*表示的X的图案
//实际上就是输出一个二维数组，只是有些地方是空格而已
//要求一直输入就一直会有输出
//int main() {
//	int n = 0;
//	while (scanf("%d", &n) == 1) {//表示输入成功
//		int i = 0;
//		int j = 0;
//		for (int i = 0; i < n; i++) {
//			for (int j = 0; j < n; j++) {
//				if (i == j || i + j == (n - 1)) printf("*");
//				else printf(" ");
//			}
//			printf("\n");
//		}
//	}
//
//	return 0;
//}

//输入一个年份和月份，输入这个月有多少天
int isLeapYear(int n) {
	return ((n % 4 == 0 && n % 100 != 0) || (n % 400 == 0));
	//逻辑操作符  如果为真就是1 假就是0 
}
//int getDay() {
//	int y = 0;
//	int m = 0;
//	int d = 0;
//	int days[13] = { 0,31,28,31,30,31,30,31,30,31,30,31 };
//	//最前面放一个0 让下标和月份对应起来
//	while (scanf(" %d%d", &y, &m) == 2) {//表示两个值都获取正确//数字的%d可以连一起，但是字符不行
//		int d = days[m];
//		if (isLeapYear(y) && m == 2) {
//			d++;
//		}
//		printf("%d\n", d);
//
//	}
//	return d;
//}




