#pragma once
#include <iostream>
using namespace std;
//要用到point类
#include "Point.h"
//Circle的声明

class Circle {
	//在类中可以让另一个类作为本类的一个成员
private:
	int r;//半径
	Point p;//圆心
public:
	void setR(int rr);
	int getR();
	void setP(Point pp);
	Point getP();
};
