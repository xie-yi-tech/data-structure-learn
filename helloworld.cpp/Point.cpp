#pragma once//防止头文件重复包含
#include "Point.h"
//点类
//只留住所有的函数的实现
//这些都是成员函数，要告诉作用域说明是一个成员函数
//整体缩进：选中 shift+tab
int Point::getX() {
	return x;
}
int Point::getY() {
	return y;
}
void Point::setX(int xx) {
	x = xx;
}
void Point::setY(int yy) {
	y = yy;
}



