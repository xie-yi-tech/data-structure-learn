//#define _CRT_SECURE_NO_WARNINGS
//#include "puzzle.h"
//#include "stdio.h"
//
////方向试探的表示
//typedef struct Direction {
//	//x y方向的增量(increment)
//	int incX;
//	int incY;
//} Direction;
//
//
//Direction direct[4] = { {0,1},{1,0},{0,-1},{-1,0} };
////定义一个数组（每一个元素都是Directioin类型）
////每一个下标代表一个移动的方向
////direct  //incX    //incY
////0         0        1  (向右移动） （X,Y)--(X,Y+1)
////1         1        0  (向下移动） （X，Y）--(X+1,Y)
////2         0       -1  （向左移动） (X,Y-1)
////3        -1        0  （向上移动） (X-1,y)
////从（X，Y）点按照某一个方向到达新的点（line，col）的坐标为：line=X+direc[v].incX;  col=y+direc[v].incY
//
////防止重复到达某一点：
//// 到达某一点的时候可以把对应的maze[i][j]置为-1 ，其他未到达过的点只能是0或1，就可以与未到达过的点分别开来
////走迷宫的顺序：右下左上
////每走一步就 压栈记录位置，当有死胡同，就弹栈到上一步去，再检查其他方向有没有走的可能
////定义一个迷宫数组：
////多加了两行墙壁
//
////定义一个方法把迷宫的路线全部都放在一个栈中
//Status findPath(int maze[M + 2][N + 2], SqStack *s) {
//	//1.初始化的操作
//	int x, y, di;//当前处理的单元的  横纵坐标和方向
//	int line, col;//迷宫数组下一个单元的 行列坐标
//	maze[1][1] = -1;
//	Box temp={1,1,-1};//为什么要输入-1，因为后面要+1
//	push(s, temp);
//	//循环开始
//	while (!isEmpty(*s)) {
//		//当遇到了死胡同的时候，就会执行这些语句
//		pop(s, &temp);//弹出的元素放到 temp中
//		x = temp.x; y = temp.y; di = temp.di + 1;
//		while (di < 4) {//尝试所有的方向
//			line = x + direct[di].incX;
//			col = y + direct[di].incY;
//			if (maze[line][col] == 0) {
//				//temp = { x,y,di };
//				temp.x = x; temp.y = y; temp.di = di;
//				push(s,temp);
//				x = line; y = col; maze[line][col] = -1;
//				if (x == M && y == N) {
//					return TRUE;
//				}//当前节点是终点 执行到终点了
//				else di = 0;
//			}
//			else di++;//换下一个方向
//		}
//		//当循环结束之后,所有的方向都判断完毕了，还没有返回TRUE，说明遇到了死胡同，需要弹出元素
//	}
//	return FALSE;//没有出入，一直是死胡同，一直弹出，直到所有的元素全都弹出，就结束了
//}
//
//void printpuzzle(SqStack *s) {
//	for (ElemType* p =s->base; p < s->top;p++){
//		printf("(%d , %d)\n",p->x, p->y);
//	}
//	printf("(%d , %d)\n",M,N);
//
//}

 

