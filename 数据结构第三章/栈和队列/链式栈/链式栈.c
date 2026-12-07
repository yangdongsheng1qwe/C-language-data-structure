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
typedef struct Node {
	ElemType e;
	struct Node* next;
}Node,*NodeList;
typedef struct {
	NodeList top;
	NodeList base;
	int size;
}*Stacklist;
Stacklist InitStack(int size) {
	Stacklist S = (Stacklist)malloc(sizeof(*S));
	S->top = S->base;
	S->size = size;
	return S;
}
ElemType GetTop(Stacklist S) {
	if (!S)exit(OVERFLOW);
	if (S->base == S->top)return NULL;
	return S->top->e; //这里的top是直接指向e
}
Status Push(Stacklist s, ElemType e) {
	if (!s)exit(OVERFLOW);
	s->top->next = malloc(sizeof(Node));
	s->top->next->e = e;
	s->top = s->top->next;
	return 
}
//放弃设计 我认为设计成没有头结点的线性表只有从第一个元素删除插入操作才符合
