#define _CRT_SECURE_NO_WARNINGS
#include "head.h"

typedef struct BiNode {
	ElemType data;
	struct BiNode* lchild, * rchild;
}BiNode, * BiTree;


//栈的知识
//栈里面装的应该是节点类型，(或者存储类型的指针都行）才可以方便找到右子树
typedef struct {
	BiNode* base;//栈底指针
	BiNode* top;//栈顶指针的上一个元素（压栈该存入的位置）
	int stacksize;//栈可用的最大容量
}SqStack;
//1.初始化一个顺序栈
Status initStack(SqStack* s);
//2.顺序栈的入栈
Status push(SqStack* s, BiNode T);
//3.顺序栈的出栈
Status pop(SqStack* s, BiNode* e);
//4.取顺序栈栈顶的元素
Status getTopELem(SqStack s, BiNode* e);

//队列的知识
//存储的是节点类型（也可以存储指向节点类型的指针）
//循环顺序队列的类型定义：
typedef struct {
	BiNode* base;//初始化的动态分配存储空间
	int queueSize;//这个也可以不写
	int front;   //头下标
	int rear;    //尾下标（其实是要插入的位置）
}SqQueue;
//1.初始化一个循环队列
Status InitQueue(SqQueue* Q);
//2.循环队列的入队
Status enterQueue(SqQueue* Q, BiNode e);
//3.循环对列的出队
Status gooutQueue(SqQueue* Q, BiNode* e);


//1.二叉树的先序遍历
Status preOrderTraverse(BiTree T);
//2.写法二
void pre(BiTree T);
//3.二叉树的中序遍历
Status InOrderTraverse(BiTree T);
//4.二叉树的后序遍历
Status postOrderTraverse(BiTree T);
//5.二叉树的非递归中序遍历
Status InOrderTravers2(BiTree T);
//6.利用先序序列创建一棵二叉树
Status creatBiTree(BiTree* T);
//7.二叉树的层序遍历
void levelOrder(BiTree T);
//8.复制二叉树
void copy(BiTree T, BiTree *newT);
//9.计算二叉树的深度
int depth(BiTree T);
//10.计算二叉树中节点的总个数
int nodeCount(BiTree T);
//11.计算二叉树中叶子节点的个数
int leafCount(BiTree T);
void test1();
void test2();
