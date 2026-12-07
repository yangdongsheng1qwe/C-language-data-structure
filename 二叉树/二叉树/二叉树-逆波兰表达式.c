#include"stack.h"
#include<stdbool.h>
#define TElemType char
typedef struct BitNode {
	TElemType data;
	struct BitNode* lchild, *rchild;
}BitNode,*BitTree;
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
	scanf_s(" %c", &c);
	if (c == '#')return NULL;
	else {
		t = (BitTree)malloc(sizeof(BitNode));
		t->data = c;
		t->lchild = Inputtnultobit(t->lchild);
		t->rchild = Inputtnultobit(t->rchild);
	}
	return t;
}
//打印的函数随便使用
void visit(TElemType e) {
	printf("%c",e);
}
//先序序列递归
Status Frontxuprint(BitTree t,void(*visit)(TElemType e)) {
	if (!t)return ERROR;
	visit(t->data);
	Frontxuprint(t->lchild,visit);
	Frontxuprint(t->rchild,visit);
}
//中序递归
Status betxuprint(BitTree t, void(*visit)(TElemType e)) {
	if (!t)return ERROR;
	betxuprint(t->lchild, visit);
	visit(t->data);
	betxuprint(t->rchild, visit);
}
//后序递归
Status afterxuprint(BitTree t, void(*visit)(TElemType e)) {
	if (!t)return ERROR;
	visit(t->data);
	afterxuprint(t->lchild, visit);
	afterxuprint(t->rchild, visit);
}
//实现先用栈转成逆波兰表达式 然后存储在二叉树
//假设只有三种运算优先符 {}[]() 运算符*/%-+
//第一种方案是三个栈一个运算符栈 一个数字栈 一个运算优先符栈来存储 
bool Yunsuanfu(char c) {
	if (c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}') {
		return true;
	}
	return false;
}
bool Yunsuan(char c) {
	if (c == '-' || c == '+' || c == '*' || c == '/' || c == '%' ) {
		return true;
	}
	return false;
}
BitTree zhannier() {
	char h;
	scanf_s("%c", h);
	Stack yunsuanfu = InitStack();
	Stack yunsuan = InitStack();
	Stack suanshu = InitStack();
	if (Yunsuanfu(h)) {

	}
}
int main() {
	BitTree t = NULL;
	t = Inputtnultobit(t);
	Frontxuprint(t, visit);
}