#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define TRUE 1
#define FALSE 0
#define OK 1
#define ERROR 0
#define INFEASIBLE -1
#define OVERFLOW -2
typedef int ElemType;
typedef int Status;
typedef struct Node{
	ElemType* base; //栈低元素
	ElemType* top; //栈顶指针
	int size; //栈的容量
}*SqStack;
SqStack InitStack(int size) {
	SqStack S = (SqStack)malloc(sizeof(*S));
	if (!S)exit(OVERFLOW);
	if (!(S->base = (ElemType*)malloc(sizeof(ElemType) * size)))
		exit(OVERFLOW);
	S->top = S->base;
	S->size = size;
	return S;
}
//返回栈顶元素
//返回值类型是ElemType 参数是栈
ElemType GetTop(SqStack S) {
	if (!S)exit(OVERFLOW);
	if (S->base == S->top)return ERROR;
	ElemType e = *(S->top-1); //top指向的永远是栈顶元素的下一个元素
	return e;
}
//入栈 返回状态值 
Status Push(SqStack S, ElemType e) {
	if (!S)exit(OVERFLOW);
	//空间不够 扩容
	if ((S->top - S->base) == S->size) {
		S->base = (ElemType*)realloc(S->base, sizeof(ElemType) * S->size * 2);
		if (!S->base)
			exit(OVERFLOW);
		S->top = S->base + S->size; //这个地方值得注意realloc返回的是一个新的地址不是在原来的地址上进行扩建
		//所以不要在这个前写赋值 同样的size也要写在后面才对
		S->size *= 2; 
	}
	*(S->top) = e;
	S->top++;
	return OK;
}
//出栈 返回状态值
ElemType Pop(SqStack S) {
	if (!S)exit(OVERFLOW);
	if (S->base == S->top) return ERROR;
	ElemType e = *(--S->top);
	return e;
}
//判断是否是空栈
Status IsnullsQ(SqStack s) {
	if (!s)return ERROR;
	if (s->base == s->top)
		return OK;
	return FALSE;
}

//本质上我认为数据结构内部是这些底层设计但是具体到算法就是使用它们构造的方法进行设计
//所以接下来我只使用我构造的栈来进行数值转换的计算
int main() {
	//进值转换 十进制转换为别的进制 整数
	//方法:除以进制 反复除 最终得到余数 余数从下到上的结构
	int n,m;
	printf_s("请说出几进制\n");
	scanf_s("%d", &n);
	printf_s("数是多少");
	scanf_s("%d", &m);
	SqStack s = InitStack(4);
	int p = m;
	while (p >= n) {
		Push(s, p % n);
		p = p / n;
	}
	Push(s, p);
	while (!IsnullsQ(s)) {
		printf_s("%d", Pop(s));
	}
}