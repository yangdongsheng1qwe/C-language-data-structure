#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define TRUE 1
#define FALSE 0
#define OK 1
#define ERROR 0
#define INFEASIBLE -1
#define OVERFLOW -2
typedef int Status; //函数类型
typedef int ElemType;
//线性表---单链表
typedef struct LNode{
	ElemType data; //数句域
	struct LNode* next;//指针与
}LNode,*LinkList;
LinkList InitList() {
	LinkList L ;
	if (!(L = (LNode*)calloc(1,sizeof(LNode))))
		exit(OVERFLOW);
	return L;
}
LinkList freeList(LinkList L) {
	if (L) {
		LinkList q = L->next;
		while (L != NULL) {
			q = L;
			{
				L = L->next;
				free(q);
			}
		}
		return NULL;
	}
}
int ListLen(LinkList L) {
		if (!L)return ERROR;
		int i = 0;
		L = L->next;
		while (L != NULL) {
			i++;
			L = L->next;
		}
		return i;
	}
	
ElemType GetElem(LinkList L, int i) {
	if (!L || i<1 || i>ListLen(L))return ERROR;
	int j = 0;
	L = L->next;
	while (L != NULL) {
		j++;
		if (j == i) {
			return L->data;
		}
		L = L->next;
	}
}
Status PutElem(LinkList L,int i,ElemType e) {
	if (!L)return ERROR;
	if (ListLen(L) < i || i < 1)return ERROR;
	int j = 0; 
	while (L != NULL) {
		L = L->next;
		j++;
		if (j == i) {
			L->data = e;
			return TRUE;
		}
	}
}
int LocateElem(LinkList L, ElemType e, Status(*equal)(ElemType, ElemType)) {
	if (!L)return ERROR;
	int i = 0;
	L = L->next;
	while (L != NULL) {
		i++;
		if (equal(e, L->data)) {
			return i;
		}
		L = L->next;
	}
	return 0;
}
Status ListInsert(LinkList L, int i, ElemType e) {
	if (!L)return ERROR;
	if (i < 1 || i>ListLen(L)+1)return ERROR;
	int j = 0;
	LNode* q = (LNode*)malloc(sizeof(LNode));
	if (!q) {
		return ERROR;
	}
	LinkList pre = L;
	while (L != NULL) {
		L = L->next;
		j++;
		if (i == j) {
			pre->next = q;
			q->data = e;
			q->next = L;
			return TRUE;
		}
		pre = pre->next;
	}
}
Status ListDelete(LinkList L, int i) {
	if (!L)return ERROR;
	if (i < 1 || i>ListLen(L))return ERROR;
	int j = 0;
	LinkList pre = L;
	while (L != NULL) {
		L = L->next;
		j++;
		if (i == j) {
			pre->next = L->next;
			free(L);
			return TRUE;
		}
		pre = pre->next;
	}
}
