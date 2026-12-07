#include<stdio.h>
#include<stdlib.h>
#define Elemtype BitTree
#define OK 1
#define ERROR 0
#define Status int
#define size 16
#define Fullerror 0
#include<stdbool.h>
#define TElemType char
typedef struct BitNode {
	TElemType data;
	struct BitNode* lchild, * rchild;
}BitNode, * BitTree;
//组建并返回二叉树的 其中根节点为e 左二叉树是L 右二叉树是R
BitTree MakeBitTree(TElemType e, BitTree L, BitTree R) {
	BitTree t = (BitTree)malloc(sizeof(BitNode));
	if (t)return ERROR;
	t->data = e;
	t->lchild = L;
	t->rchild = R;
	return t;
}
//带空节点的二叉树的先序序列可以确定唯一的二叉树所以我们打算采用他来实现这个塞二叉树的方法
//假定输入的全是字符 字符可以处理 但是数字和加减乘除不能处理
BitTree Inputtnultobit(BitTree t) {
	char c;
	scanf_s("%c", &c);
	if (c == '#')return NULL;
	else {
		t = (BitTree)malloc(sizeof(BitNode));
		t->data = c;
		t->lchild = Inputtnultobit(t->lchild);
		t->rchild = Inputtnultobit(t->rchild);
	}
	return t;
}
//队列的数据结构
//数组和两个指向头结点和尾节点的序列
typedef struct Node {
	Elemtype arr[size];
	int head;
	int tail; //c语言本身就是不允许结构体内部赋值的 但是c++11之后可以
}*queue;
//初始化队列
queue Initqueue() {
	queue q = (queue)malloc(sizeof(struct Node));
	q->head = 0;
	q->tail = 0;
	//设计时如果这两者相等则为null
	return q;
}
//增加元素到队列里面 入队
Status Enqueue(queue q, Elemtype e) {
	//尾节点加一 同时检验一下是否满了满了添加失败
	if((q->tail+1)% size ==q->tail)
	{
		return Fullerror;
	}
	else {
		//添加元素同时进行++
		q->arr[q->tail] = e;
		q->tail = (q->tail + 1) % size;
		return OK;
	}
	//注意一直还有一个元素没使用
}
//删除元素 出队
Elemtype dequeue(queue q) {
	//看是否有元素 没元素就返回
	if (q->head == q->tail)
		return 0;
	else {
		int t = q->head;
		q->head = (q->head + 1) % size;
		return q->arr[t];
	}
}
//判空
Status Isemptyqueue(queue q) {
	if (q->head == q->tail)
		return OK;
	else
		return ERROR;
}
//判满
Status Isfullqueue(queue q) {
	if ((q->tail + 1) % size == q->head)
		return OK;
	else
		return ERROR;
}

//打印的函数随便使用
void visit(TElemType e) {
	printf("%c", e);
}
//先序序列递归
Status Frontxuprint(BitTree t, void(*visit)(TElemType e)) {
	if (!t)return ERROR;
	visit(t->data);
	Frontxuprint(t->lchild, visit);
	Frontxuprint(t->rchild, visit);
}