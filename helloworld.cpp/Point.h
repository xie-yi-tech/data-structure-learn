#pragma once
#include <iostream>
using namespace std;
//Point类的分文件编写
//留住函数的声明和成员变量的声明
//点类
class Point {
private:
	int x;
	int y;
public:
	int getX();
	int getY();
	void setX(int xx);
	void setY(int yy);

};
