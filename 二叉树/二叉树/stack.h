#pragma once
#include<stdio.h>
#include<stdlib.h>
#define OK 1
#define ERROR 0
#define Elemtype char
#define Status int
//完成堆的设计 主要集中链式栈
typedef struct Node {
	Elemtype e;
	struct Node* next;
}Node,*Stack;
//初始化一个空栈 
 Stack InitStack() {
	Stack s;
	if (s = (Stack)malloc(sizeof(Node))) {
		return s;
	}
	return ERROR;
}
//清空栈 失去栈 使栈彻底失灵
 Status Freestack(Stack s) {
	 Node* p;
	 if (s) {
		p = s;
		s = s->next;
		free(p);
	 }
	 return OK;
 }
 //入栈设计
 //返回值必须是stack
 Stack Push(Stack s, Elemtype e) {
	 Node* p = (Stack)malloc(sizeof(Node));
	 if (p) {
		 return ERROR;
	 }
	 p->e = e;
	 p->next = s;
	 return p;
 }
 //出栈
 Stack Pop(Stack s) {
	 if (s->next == NULL)
		 return ERROR;
	 return s->next;
 }
 //得到栈顶元素
 Elemtype GetTop(Stack s) {
	 if (s->next == NULL)
		 return ERROR;
	 return s->e;
 }