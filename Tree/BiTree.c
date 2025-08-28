#define _CRT_SECURE_NO_WARNINGS
#include "BiTree.h"
#include "stdio.h"
#include "stdlib.h"

//1.初始化一个顺序栈
Status initStack(SqStack* s) {
	s->base = (BiNode*)malloc(MAXSIZE * sizeof(BiNode));
	if (!(*s).base)   exit(1);
	s->top = s->base;
	s->stacksize = MAXSIZE;
	return TRUE;
}
//2.顺序栈的入栈
Status push(SqStack* s, BiNode T) {
	//1.先排除栈满了的情况
	//s存的是地址值，表示指向栈s的指针
	if (s->top - s->base == s->stacksize) return FALSE;
	*(s->top) = T;
	(s->top)++;
	return TRUE;
	//或者合并  *(s->top)++ = e;  *s.top++=e;*的优先级更高
}
//3.顺序栈的出栈
Status pop(SqStack* s,BiNode* e) {
	//用e返回弹出的值
	if (s->top == s->base) return FALSE;
	//直接top指针下移动，不需要修改值
	--s->top;
	*e = *(s->top);//指针所指向的值
	return TRUE;
}
//4.取顺序栈栈顶的元素
Status getTopELem(SqStack s, BiNode* e) {
	if (s.top == s.base) return FALSE;
	*e = *(s.top - 1);
	return TRUE;
}


//1.初始化一个循环队列
Status InitQueue(SqQueue* Q) {
	Q->base = (BiTree)malloc(sizeof(BiNode) * MAXSIZE);
	if (!Q->base) exit(1);
	Q->front = 0;
	Q->rear = 0;
	return OK;
}
//2.循环队列的入队
Status enterQueue(SqQueue* Q, BiNode e) {
	//队满
	if ((Q->rear + 1) % MAXSIZE == Q->front)  return ERROR;
	//新元素加入对尾
	Q->base[Q->rear] = e;
	//队尾指针+1
	Q->rear = (Q->rear + 1) % MAXSIZE;
	return OK;
}
//3.循环对列的出队
Status gooutQueue(SqQueue* Q,BiNode* e) {
	//队空
	if (Q->front == Q->rear) return ERROR;
	//保存队头元素
	*e = Q->base[Q->front];
	//队头指针+1
	Q->front = (Q->front + 1) % MAXSIZE;
	return OK;
}



//1.二叉树的先序遍历
Status preOrderTraverse(BiTree T) {
	//1，递归出口：什么都不做直到结束方法 或者 提前结束方法
	if (T == NULL) return OK;
	//规律
	//访问根节点
	printf("%c ", T->data);
	//递归遍历左子树
	preOrderTraverse(T->lchild);
	//递归遍历右子树
	preOrderTraverse(T->rchild);
	return OK;
}
//2.写法二
void pre(BiTree T) {
	//出口就是什么都不做，不会再递归下去
	if (T != NULL) {
		printf("%d ", T->data);
		pre(T->lchild);
		pre(T->rchild);
	}
}
//3.二叉树的中序遍历
Status InOrderTraverse(BiTree T) {
	if (T == NULL) return OK;
	InOrderTraverse(T->lchild);
	printf("%c ", T->data);
	InOrderTraverse(T->rchild);
	return OK;
}
//4.二叉树的后序遍历
Status postOrderTraverse(BiTree T) {
	if (T == NULL) return OK;
	postOrderTraverse(T->lchild);
	postOrderTraverse(T->rchild);
	printf("%c ", T->data);
	return OK;
}
//5.二叉树的非递归中序遍历
Status InOrderTravers2(BiTree T) {
	//1.定义一个遍历用的指针
	BiTree p=T;
	//2.定义一个栈用于存储根节点
	SqStack s; BiNode q;
	//3.初始化这个栈
	initStack(&s);
	//4.开始遍历
	while (p || s.top != s.base) {//栈不为空
		//有元素的节点就看成一个根节点
		if (p) { push(&s, *p); p = p->lchild; }  //也可以用循环
		//没有左孩子,直接弹出栈顶元素找根
		else {
			pop(&s, &q);
			printf("%c ", q.data);
			p = q.rchild;
		}
	}
	return OK;
}
//6.利用先序序列创建一棵二叉树
Status creatBiTree(BiTree* T) {
	//输入根节点
	ElemType ch;
	//scanf("%c", &ch);//会直接读取 包括空白字符   
	//如果想要输入空格就用前面加一个空格  这样就会每次读取一个非空白字符
	//当在scanf后面加空格时，会跳过任何空白字符（包括换行和空格） 去找下一个非空白符去读取
	scanf("%c", &ch);
	if (ch == '#')  *T= NULL;//这里T没有加* 一直报错
	else {
		if (!(*T = (BiTree)malloc(sizeof(BiNode))))   exit(1);
		//生成根节点
		(*T)->data = ch;
		//构造左子树
		creatBiTree((&(*T)->lchild));//*T->lchild是一个BiTree类型的指针，但是要输入的是BiTree的地址
		//构造右子树
		creatBiTree((&(*T)->rchild));
	}
	return OK;
}
//7.二叉树的层序遍历
void levelOrder(BiTree T) {
	//1.准备工作
	BiNode binode = { 'C',NULL,NULL };
	BiTree p=& binode;//构造一个节点给p初始化用
	SqQueue Q;
	InitQueue(&Q);
	//2.根节点的入队(进入的是节点，故用*p）
	enterQueue(&Q, *T);
	//3.队不为空就循环
	while (Q.front != Q.rear) { 
		//4.出队节点p(每出一个结点 就 入他们的孩子）
		gooutQueue(&Q, p);//出队节点的地址  用p接收
		//有问题终于找到错误了我的老天爷呀
		// 这里的p和T指向的是同一个空间，
		// 当有p指向出队元素的时候，p里面存放的时出队元素的地址，覆盖了原来存放的地址
		// 但是此时，P 和T指向的是同一块空间 ，此时T的值也会跟着改
		//5.访问节点p
		printf("%c ", p->data);
		//6.有左孩子就入队
		if (p->lchild) enterQueue(&Q, *(p->lchild));
		//7.有右孩子就入队（入对的是节点）
		if (p->rchild) enterQueue(&Q, *(p->rchild));
	}
}
//8.复制二叉树
void copy(BiTree T, BiTree* newT) {
	//newT用的是值传递，存储的地址值相同，指向同一块空间
	// 这个方法里对newT所指向的内容发生了变化，但是方法结束之后newT释放，没有改变实参
	//报错原因： 应该要把newT给返回
	//1.如果树是空树
	if (T == NULL)  *newT = NULL; 
	else {
		//2，新创建一个节点
		(*newT )= (BiTree)malloc(sizeof(BiNode));
		if (!*newT) exit(1);
		//3.复制根节点
		(*newT)->data = T->data;
		//4.复制左子树(注意第二个参数传递）
		copy(T->lchild, &(*newT)->lchild);
		//5.复制右子树
		copy(T->rchild, &(*newT)->rchild);
	}
}
//9.计算二叉树的深度
int depth(BiTree T) {
	//与传入的指针不同，但存的地址相同，指向同一棵树
	//如果是空树
	if (T == NULL) return 0;
	else {
		int m = depth(T->lchild);
		int n = depth(T->rchild);
		if (m > n)  return m + 1; 
		else   return n + 1;
	}
}
//10.计算二叉树中节点的总个数
int nodeCount(BiTree T) {
	//如果为空树，结点的个数为0
	if (T == NULL) return 0;
	//否则，节点的个数=左+右+1
	else return nodeCount(T->lchild) + nodeCount(T->rchild) + 1;
}
//11.计算二叉树中叶子节点的个数
int leafCount(BiTree T) {
	//如果是空树，返回0
	if (T == NULL) return 0;
	//如果树只有一个节点（是叶子节点）返回1
	if (T->lchild == NULL && T->rchild == NULL) return 1;
	//左树上的叶子节点的个数+右数上叶子节点的个数
	else return leafCount(T->lchild) + leafCount(T->rchild);
}


//1.练习1
//定义一个方法用于判断一颗二叉树是不是对称的（根的中心轴对称）
Status isDuiChen(BiTree T) {
	//1.根结点的两个孩子相同
	if (T->lchild->data != T->rchild->data) return ERROR;
	//2.根节点的左孩子的左子树 要和根节点的右孩子的右子树相同
	if (isequal(T->lchild->lchild, T->rchild->rchild) == ERROR)  return ERROR;
	//3.根节点的左孩子的右子树 要和根节点的右孩子的左子树相同
	if (isequal(T->lchild->rchild, T->rchild->lchild) == ERROR) return ERROR;
	return TRUE;
}
//定义一个方法判断两棵二叉树相不相等
Status isequal(BiTree T1, BiTree T2) {
	if (!T1 && !T2) {
		 return TRUE;
	}//两个都为空
	else if(T1&&T2) {
		//根节点要相同
		if (T1->data != T2->data) return ERROR;
		//根节点的左右子树要相同
		if(isequal(T1->lchild, T2->lchild)==ERROR) return ERROR;
		if (isequal(T1->rchild, T2->rchild) == ERROR) return ERROR;
	}
	else {//一个为空 一个不为空
		return ERROR;
	}
	return OK;
}
void test1() {
	BiTree T1;
	printf("请输入先序序列的二叉树（要加上#号）:");
	creatBiTree(&T1);
	if (isDuiChen(T1)) printf("TRUE\n");//为什么你不传参啊 一直运行不对
	else printf("ERROR\n");
}

//2.练习2
//定义一个方法用于打印路径
void printPath(int path[], int pathlen) {
	for (int i = 0; i < pathlen; i++) {
		printf("%d ", path[i]);
	}
	printf("\n");
}
//定义一个方法用于查找路径和为sum的所有路径
//每一次递归都会创建新的局部变量path和pathlen，每次递归调用都会创建一个新的局部变量来存储当前的路径，每个递归调用都有自己的独立的路径数组，从而避免了不同路径之间值的相互干扰
void findPath(BiTree T, int sum, int path[], int pathlen) {
	if (T == NULL) return;
	//将当前结点添加到路径中
	path[pathlen] = T->data-'0';//把一个字符变成数字
	pathlen++;
	//检查是否到达了叶子节点并且路径之和为sum
	if (T->lchild == NULL && T->rchild == NULL && sum == T->data-'0') {
		printPath(path, pathlen);
	}
	else {
		//继续递归查找左子树和右子树
		findPath(T->lchild, sum - (T->data-'0'), path, pathlen);
		findPath(T->rchild, sum - (T->data-'0'), path, pathlen);
	}
}
void test2() {
	printf("-----构造二叉树-------\n");
	BiTree T1;
	printf("请输入先序序列的二叉树（要加上#号）:");
	creatBiTree(&T1);
	int sum = 0;
	printf("请输入一个路径之和：");
	scanf("%d", &sum);
	//定义一个数组用于存放所有路径的值
	int path[100] = { 0 };//假设路径长度不超过100
	printf("所经过的顶点为:\n");
	findPath(T1, sum, path, 0);
}



