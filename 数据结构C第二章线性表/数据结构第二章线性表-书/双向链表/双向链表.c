#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define TRUE 1
#define FALSE 0
#define OK 1
#define ERROR 0
#define errV 0
#define INFEASIBLE -1
#define OVERFLOW -2
typedef int Status; //函数类型
typedef int ElemType;
typedef struct DulNode {
	ElemType data;
	struct DulNode* prev;
	struct DulNode* next;
}DulNode,*DulLinkList;
DulLinkList InitList() {
	DulLinkList L;
	if (L = (DulNode*)malloc(sizeof(DulNode))) {
		L->next = NULL;
		L->prev = NULL;
		return L;
	}
	return ERROR;
}
DulLinkList FreeList(DulLinkList L) {
	if (!L)return ERROR;
	DulLinkList q ;
	while (L != NULL) {
		q = L;
		L = L->next;
		free(q);
	}
	return NULL;
}
int ListLen(DulLinkList L) {
	if (!L)return ERROR;
	int i = 0;
	L = L->next;
	while (L != NULL) {
		L = L->next;
		i++;
	}
	return i;
}
ElemType GetElem(DulLinkList L, int i) {
	if (!L || i<1 || i>ListLen(L))return errV;
	int j = 0;
	while (j < i) {
		L = L->next;
		j++;
	}
	return L->data;
}
Status PutElem(DulLinkList L, int i, ElemType e) {
	if (!L || i<1 || i>ListLen(L))return errV;
	int j = 0;
	while (j < i) {
		L = L->next;
		j++;
	}
	L->data = e;
	return TRUE;
}
int LocateElem(DulLinkList L, ElemType e, Status(*equal)(ElemType, ElemType)) {
	if (!L)return ERROR;
	L = L->next;
	int i = 1;
	while (L != NULL) {
		if (equal(e, L->data)) 
			return i;
		i++;
		L = L->next;
	}
	return 0;
}
Status ListInsert(DulLinkList L, int i, ElemType e) {
	if (!L || i<1 || i>ListLen(L) + 1)return ERROR;
	int j = 0;
	while (j < i-1 && L->next != NULL) {
		L = L->next;
		j++;
	}
	DulNode* q = (DulNode*)malloc(sizeof(DulNode));
	if (!q)
		return ERROR;
	q->data = e;
	q->next = L->next;
	q->prev = L;
	if (L->next)          // 只有后面有结点时才更新前驱
		L->next->prev = q;
	L->next = q;
	return TRUE;
}
Status ListDelete(DulLinkList L, int i) {
	if (!L || i<1 || i>ListLen(L))return ERROR;
	int j = 1;
	L = L->next;
	while (j < i && L != NULL) {
		L = L->next;
		j++;
	}
	L->prev->next = L->next;
	if(L->next)
		L->next->prev = L->prev;
	free(L);
	return TRUE;
}
