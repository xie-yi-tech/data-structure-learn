#define _CRT_SECURE_NO_WARNINGS
#include "head.h"
//二叉排序树的递归查找
BSTree searchBST(BSTree T, keyType key) {
	if (!T || key == T->data.key) return T;//返回结点的地址
	else if (key < T->data.key) return searchBST(T->lchild, key);//在左子树中继续找
	else  return searchBST(T->rchild, key);//在右子树中继续找
}