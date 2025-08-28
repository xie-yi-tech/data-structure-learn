#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>
#include "head.h"

//定义一个链表的节点类型
typedef struct Lnode {
	ElemType data;
	struct Lnode* next;
} Lnode, * LinkList;

//基本操作：
//1.p指向头节点：p=L；
//2.s指向首元节点：s=L->next;
//3,p指向下一个节点:p=p->next;

//1，初始化一个空链表
LinkList initalizeList() {
	//1.生成一个头节点 并用头指针指向它
	LinkList head = (LinkList)malloc(sizeof(Lnode));
	if (head == NULL) exit(1);
	//2.将头节点的指针域置空
	head->data = 0;//这一步可以不做
	head->next = NULL;
	return head;
}
//方案2：没有返回值
Status initalizeList1(LinkList* L) {
	//这里就必须要加* 因为只有一个节点
	//因为L的值 从没有到有（开辟了头结点的空间），所以用了*
	*L = (LinkList)malloc(sizeof(Lnode)); //L是一个指针变量，只能解引用
	if (*L == NULL) exit(1);//*L表示L这个头指针
	(*L)->next = NULL;
	(*L)->data = 0;
	return OK;
}
//2，判断链表是否为空
Status isEmpty(LinkList L) {
	//空表是指链表中没有元素，但是头指针和头节点依然存在
	//只要判断头节点的指针域是否为空
	return L->next == NULL;
}
//3，单链表的销毁（头指针和头节点都没有了）
void destoryList(LinkList* L) {
	//思路：从头指针开始，依次释放所有的节点（头指针和头节点都没了）
	LinkList P;//引入一直指针变量指向要销毁的节点(Lnode *P)
	while (*L) {//当*L 这个指针不是空的时候
		//先让L和p指向同一个节点
		P = *L; //*L表示一个头指针
		//再让*L这个头指针向前移动
		*L = (*L)->next;
		//删除P所指向的节点
		free(P);
	}
}
//4.清空链表
void clearList(LinkList* L) {
	//链表仍然存在，但是链表中没有元素（头指针和头节点依然存在）
	//思路：从首元节点开始，依次释放所有的节点，并将头节点的指针域置为空
	LinkList p, q;
	p = (*L)->next; //*L表示头指针
	//但是不能直接删除P 否则没有下一个节点的地址了
	while (p) {//p不为空 才能删除
		//1.放q放在p的右边
		q = p->next;
		//2.现在就可以删除p了
		free(p);
		//3.把p指向q的位置
		p = q;
	}
	//循环结束之后，qp都指向空，节点删除完毕
	(*L)->next = NULL;
}
//5.求链表的长度
int getLen(LinkList L) {
	LinkList p = L->next;//p 指向首元节点
	int count = 0;
	while (p) {//每指一个 count就+1
		count++;
		p = p->next;//最后一次 p会指向NULL
		//所以这条语句 后面 还要操作的话要慎重
	}
	return count;
}
//6.查找链表中（带头结点）的第i个元素
Status getElemI(LinkList L, int i, ElemType* e) {
	//只能一个一个顺藤摸瓜,顺序存取
	LinkList p = L->next; int j = 1;//初始化
	while (p && j < i) {//一直向后扫描，直到p指向第i个元素 或者 p为空
		p = p->next;
		j++;
	}
	//循环结束后的3种情况：
	//1.i<j（异常情况）
	//2,!p 
	if (!p || j > i) return ERROR;//i太小或太大，不存在
	//3.i==j(正确）
	*e = p->data;
	return OK;
}
//7.查找 指定数据的位置序号
int LocateElem(LinkList L, ElemType e) {
	LinkList p = L->next;
	int j = 1;
	while (p && p->data != e) {//p要放在前面，有短路作用
		//否则当p指向NULL时，p->data会报错
		p = p->next;
		j++;
	}
	//循环结束之后的两种情况：p指向了空  找到了元素e
	if (p) return j;
	else return 0;
}
//8.查找  指定数据的地址值
Lnode* Locate(LinkList L, ElemType e) {//左括号要是英文的
	//找到了就返回数据e的地址值，没有找到就返回NULL;
	Lnode* p = L->next;//指向首元元素
	while (p && p->data != e) p = p->next;
	return p;//如果到了最后 就返回NULL
}
//9,在第i个位置插入一个新的元素
Status insertList(LinkList* L, int i, ElemType e) {
	LinkList p = *L; int j = 0;
	//查找第i-1个元素,p指向第i-1个节点
	while (p && j < i - 1) { p = p->next; j++; }
	//异常情况:
	if (!p || j > i - 1) return ERROR;
	//正常情况：找到了第i-1个元素
	//创建一个新的节点
	LinkList s = (LinkList)malloc(sizeof(Lnode));
	if (!s) return ERROR;
	//将新节点的数据域赋值为e
	s->data = e;
	//将节点s插入L中
	//顺序不能错，否则，第i个节点的地址会丢失，
	//可以再用一个指针q指向第i个节点，（方案2）
	s->next = p->next;
	p->next = s;
	return OK;
}
//10.将线性表L中的第i个元素删除
Status deleteList(LinkList* L, int i) {
	//验证：不加*也能删除成功，只是多了一个指向首元元素的指针
	//时间复杂度：本身增删只需要o（n) 但是由于要从头查找前驱节点，所以消耗的时间复杂度为o(n)
	LinkList p = *L;
	int j = 0;
	//先找到第i-1个节点，并让指向这个节点
	while (p->next && j < i - 1) { p = p->next; j++; }
	//异常：1，i太小，j>i-1    2,i太大，当第i-1个元素到了最后一个元素就时异常了
	if (!(p->next) || j > i - 1) return ERROR;
	//j==i-1时的操作
	Lnode* q = p->next;//临时保存被删除的节点值 以备释放
	p->next = q->next;//该变删除节点前屈位置的指针域
	free(q);//此时的p-》next是后后节点了，所以要q来保存
	return OK;
}
//11.给一个单链表 添加元素(头插法/首插法）
void creatList2(LinkList* L, int n) {
	//1.先建立一个带有头结点的空表
	*L = (LinkList)malloc(sizeof(Lnode));
	if (!(*L)) exit(1);
	(*L)->next = NULL;
	//2.依次添加每一个元素
	for (int i = 0; i < n; i++) {
		//3.生成一个新的节点
		LinkList p = (LinkList)malloc(sizeof(Lnode));
		if (!p) exit(1);
		//4，输入元素的值：
		printf("请输入元素的值：%d\n", p->data);
		//5.把元素插入到表头（关键步骤）
		//不管L的后面是一长串也好，是空也罢，直接赋值过去
		p->next = (*L)->next;
		(*L)->next = p;
	}
}
//12.用尾插法建立一个单链表
LinkList creatList() {
	LinkList L;
	int n;
	//创建一个空的单链表
	L = (LinkList)malloc(sizeof(Lnode));
	if (!L) exit(1);

	L->next = NULL;
	//定义一个尾指针
	LinkList r = L;//尾指针指向头节点
	printf("请输入线性表的长度：");
	scanf("%d", &n);
	printf("请输入线性表的值：");
	for (int i = 0; i < n; i++) {
		LinkList p = (LinkList)malloc(sizeof(Lnode));
		if (!p) exit(1);
		scanf("%d", &p->data);
		p->next = NULL;
		//把p放在表尾(尾指针的好处就体现出来了）
		r->next = p;
		//尾指针指向新的尾节点
		r = p;
	}
	return L;
}
//13.打印链表
void print(LinkList L) {
	//从第一个节点开始
	LinkList P = L->next;
	while (P) {
		printf("%d ", P->data);
		P = P->next;
	}
}
//14.将一个有头节点链表逆置
LinkList reverseList(LinkList L) {
	//验证过了，形参加不加*   都会改变这个链表，不变的只是头指针
	//或者是新多了一个头指针指向首元元素
	Lnode* pre = NULL;
	Lnode* current = L->next;//指向首元节点
	Lnode* next = L->next->next;
	while (current) {
		//改变current和pre之间指针的指向
		current->next = pre;
		//移动三个指针
		pre = current;
		current = next;
		//当next出去了变成了空 这里就会报错
		next = next == NULL ? NULL : next->next;
	}
	//循环结束之后  pre位于最后一个元素  current和next都是NULL
	L->next = pre;
	return L;
}
//15.判断两个链表是否相等
Status equals(LinkList L1, LinkList L2) {
	//1.定义两个指针都指向首元节点
	LinkList p1 = L1->next;
	LinkList p2 = L2->next;
	//2.利用循环判断两个链表是否相等
	if (getLen(L1) != getLen(L2)) return 0;
	while (p1) {
		if (p1->data != p2->data)
			return 0;
		p1 = p1->next;
		p2 = p2->next;
	}
	//循环结束之后，都没有return0 那就是return 1
	return 1;
}
//16，利用 尾指针 将循环链表合并（尾指针找首尾元素非常的方便）
LinkList connnect(LinkList Ta, LinkList Tb) {
	//1.用p存下表头的节点(因为后面Ta->next会变化，就找不到表头节点了）
	LinkList p = Ta->next;
	//2.Tb的表头连在Ta的表尾
	Ta->next = Tb->next->next;
	//3.释放Tb表头节点
	free(Tb->next);//只要一个头节点就可以了
	//4.修改指针
	Tb->next = p;
	return Tb;//返回尾指针
}
//17.线性表的合并：（链表顺序表都通用）(173) (2,3,6)--(1,7,3,2,6)去除重复的元素
void unionList(LinkList* La, LinkList Lb) {
	int LaLen = getLen(*La);
	int LbLen = getLen(Lb);
	//遍历Lb
	for (int i = 0; i < LbLen; i++) {
		//取出Lb的第i+1个元素 判断*La中有没有
		ElemType e;
		getElemI(Lb, i + 1, &e);
		//如果没有就插入进去
		if (!LocateElem(*La, e))
			//因为这里要查找元素e，所以整个程序的时间复杂度是 0（Lb的长度*La的长度)
			insertList(&(*La), ++LaLen, e);
		//先自增再使用，刚好链表的长度也自增了
	}
}
//18.有序表的合并
void combineList(LinkList La, LinkList Lb, LinkList* Lc) {
	//La和Lb也可以加*（老师的）
	LinkList pa = La->next;
	LinkList pb = Lb->next;
	//用La的头节点作为Lc的头节点
	*Lc = La;
	LinkList pc = *Lc;
	//pc表示新链表的当前节点
	while (pa && pb) {
		//时间复杂度为所有的元素都加了一遍 (最坏情况）0（la的长度+lb的长度）
		if (pa->data <= pb->data) { pc->next = pa; pc = pa; pa = pa->next; }
		else { pc->next = pb; pc = pb; pb = pb->next; }
	}
	//插入剩余段
	pc->next = pa ? pa : pb;
	//释放Lb的头头节点
	free(Lb);
}
//19.用链表实现稀疏多项式的合并
//定义一个多项式的类型
typedef struct Duo {
	int  data1;//指数
	int  data2;//系数
	struct Duo* next;
}node, * Pnode;
//创建一个多项式
Pnode creatDuo() {
	int n = 0;
	int data1, data2;
	//1,先创建一个头指针
	Pnode head = (Pnode)malloc(sizeof(Lnode));
	if (!head) exit(1);
	//2.再创建一个尾指针
	Pnode r = head;
	printf("请输入多项式的项数：");
	scanf("%d", &n);
	for (int i = 0; i < n; i++) {
		//依次给链表增加项
		printf("请分别输入第%d项的指数和系数：", i + 1);
		scanf("%d%d", &data1, &data2);
		Pnode p = (Pnode)malloc(sizeof(node));
		if (!p) exit(1);
		p->data1 = data1;
		p->data2 = data2;
		r->next = p;
		//修改尾指针
		r = p;
	}
	//循环结束之后，所有的元素都添加进去了
	//将最后一个节点的next置为空
	r->next = NULL;
	return head;
}
//把两个多项式合并
Pnode fun(Pnode L1, Pnode L2) {
	Pnode L3;
	//1,两个指针分别指向两个链表的首元节点
	Pnode p1 = L1->next;
	Pnode p2 = L2->next;
	//2,将p1的头节点作为整个链表的头节点
	L3 = L1;
	//3.用指针p3表示当前的节点
	Pnode p3 = L3;
	//4.判断L1 和L2的指数值
	while (p1 && p2) {
		//（1）比较指数
		if (p1->data1 < p2->data1) {
			//（2）改变当前节点的指针域
			p3->next = p1;
			//（3）修改当前节点
			p3 = p1;
			//（4） 指针自增
			p1 = p1->next;
		}
		else if (p1->data1 > p2->data1) {
			p3->next = p2;
			p3 = p2;
			p2 = p2->next;
		}
		else {
			if (p1->data2 + p2->data2 == 0) {
				//删除这两个元素
				Pnode temp = p1;
				p1 = p1->next;//不删除的话就只有这一句话
				free(temp);
				temp = NULL;

				temp = p2;
				p2 = p2->next;
				free(temp);
				temp = NULL;//防止是一个野指针
				//再重新取比较p1和p2所指的指数yu
			}
			else {
				//修改p1指针所指的节点的系数值，同时删除p2节点
				p1->data2 += p2->data2;
				//（2）改变当前节点的指针域
				p3->next = p1;
				//（3）修改当前节点
				p3 = p1;
				//（4） 指针自增
				p1 = p1->next;

				Pnode temp = p2;
				p2 = p2->next;//本来只有这一句话
				free(temp);
				temp = NULL;
			}
		}
	}
	//5.将非空多项式的剩余部分插入到链表中
	p3->next = p1 ? p1 : p2;
	//6.释放pb的头节点
	free(L2);
	//7.返回链表
	return L3;
}

//双向链表的定义
typedef struct DuLNode {
	ElemType data;
	struct DuLNode* prior, * next;
}DuLNode, * DuLinkList;

//1.双向循环链表L的第i个位置插入一个元素e
void insertDuLinkList(DuLinkList* L, int i, ElemType e) {
	//1，先找到第i个元素
	int j = 1;
	DuLNode* p = (*L)->next;
	while (j < i) {
		p = p->next;
		j++;
	}
	//现在p指向了第i个元素
	//2.开辟一个新的空间
	DuLinkList s = (DuLinkList)malloc(sizeof(DuLNode));
	if (!s) exit(1);
	s->data = e;
	s->prior = p->prior;
	p->prior->next = s;
	s->next = p;
	p->prior = s;
}
//2.双向链表删除一个元素
void deleteDuList(DuLinkList* L, int i, ElemType e) {
	//删除第i个元素，并用e放回
	//1，先找到第i个元素(查找的时间复杂度，，因为要遍历，所以是O（n）
	int j = 1;
	DuLNode* p = (*L)->next;
	while (j < i) {
		p = p->next;
		j++;
	}
	e = p->data;
	//2.关键步骤  (仅仅删除的时间复杂度：o（1）
	p->prior->next = p->next;
	p->next->prior = p->prior;
	free(p);
}

//图书管理系统
struct Book {
	char id[20];
	char name[50];
	int price;
};
//顺序表
typedef struct {
	struct Book* elem;
	int length;
} SqList;
//链表
typedef struct LLnode {
	struct Book data;
	struct Lnode* next;
}LLnode, * LLinkList;

//练习1：判断一列数是不是回文
void test1() {
	//用双指针法
	LinkList L = creatList();
	//1.q指向最后一个元素
	LinkList q = L->next;
	while (q->next) {
		q = q->next;
	}
	//2.p指向第一个元素
	LinkList p = L->next;
	//3.比较q p所指向的节点的数据
	while (p!=q&&q->next!=p) {//p < q错误这是链表，先后顺序不定的 //先看奇数个 再看偶数个
		if (p->data != q->data) { printf("false"); return; }
		p = p->next;//这里是链表，不能	p++; q--;
		//q要指向前一个元素
		LinkList r = L;
		while (r->next != q) {
			r = r->next;
	    }
		q = r;	
	}
	printf("true");
}

//练习二：把所有小于x的节点放在前面，大于X的节点放在后面
void test2() {
	//1,先把链表和 x的值都准备好
	LinkList L = creatList();
	int x;
	printf("请输入x的值：");
	scanf("%d", &x);

	//2.把所有<x的数据创建一个新的链表
	//让p指针指向首元节点
	LinkList p = L->next;
	LinkList newList1 = (LinkList)malloc(sizeof(Lnode));
	if (!newList1) exit(1);
	//创建一个尾指针
	LinkList r = newList1;
	while (p) {
		int data = p->data;
		if (data < x) {
			LinkList LL = (LinkList)malloc(sizeof(Lnode));
			if (!LL) exit(1);
			LL->next = NULL;
			LL->data = data;
			r->next = LL;
			r = LL;
		}
		p = p->next;
	}
	//循环结束之后，所有<x的元素都在newList里面了

	//2.//2.把所有>x的数据创建一个新的链表
	//让p指针指向首元节点
	 p = L->next;
	LinkList newList2 = (LinkList)malloc(sizeof(Lnode));
	if (!newList2) exit(1);
	//创建一个尾指针
	 r = newList2;
	while (p) {
		int data = p->data;
		if (data >= x) {
			LinkList LL = (LinkList)malloc(sizeof(Lnode));
			if (!LL) exit(1);
			LL->next = NULL;
			LL->data = data;
			r->next = LL;
			r = LL;
		}
		p = p->next;
	}
	//循环结束之后，所有>x的元素都在newList里面了

	//3.把newList1和newList2连接起来(接在newList1的后面）
	LinkList q = newList1->next;
	while (q->next) q = q->next;
	//循环结束之后q位于最后一个元素
	//把两个链表拼接起来
	q->next = newList2->next;
	printf("结果为：");
	print(newList1);
}






