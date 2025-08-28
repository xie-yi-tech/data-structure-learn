#include <iostream>
using namespace std;
//定义一个学生的结构体
struct Student {
	string name;
	int grade;
};
//定义老师的结构体
struct Teacher {
	string name;
	struct Student sArray[5];
};
//创建一个赋值函数
void allocate(struct Teacher T_arr[], int len) {
	string nameSeed = "ABCDE";
	for (int i = 0; i < len; i++) {
		//给老师赋值
		T_arr[i].name = "Teacher_";
		T_arr[i].name += nameSeed[i];
		//给每一个老师的学生赋值
		for (int j = 0; j < 5; j++) {
			T_arr[i].sArray[j].name = "Student_";
			T_arr[i].sArray[j].name += nameSeed[j];
			T_arr[i].sArray[j].grade = 60;
		}
	}
}
int main() {
	//创建三个老师的数据
	struct Teacher T_arr[3];
	//给老师的信息赋值
	int len = sizeof(T_arr) / sizeof(T_arr[0]);
	allocate(T_arr, 3);//数组名就是首地址
	//打印所有的信息
}