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
//线性表顺序存储结构的-----顺序表
typedef struct {
	ElemType* elem;
	int size;//分配的存储容量
	int len; //当前长度
	int inc;  //每次扩展容量
}*List,*SqList;
SqList InitList(int size,int inc) {
	List t;
	if (!(t = (List)malloc(sizeof(List))))exit(OVERFLOW);
	if (!((t->elem) = (ElemType*)malloc(size * sizeof(ElemType))))exit(OVERFLOW);
	t->inc = inc;
	t->len = 0;
	t->size = size;
	return t;
}
SqList FreeList(SqList L) {
	if (L) {
		free(L->elem);
		free(L);
	}
	return NULL;
}
Status ListInsert(SqList L, int i, ElemType e) {
	//在L中的第i个位置插入新的数据元素e,L的长度加1 这个i值位置
	if (i<1 || i>(L->len + 1) || !L)return ERROR;
	if ((L->len) >= (L->size)) {
		L->size += L->inc;
		L->elem = (ElemType*)realloc(L->elem, (L->size) * sizeof(ElemType));
		if (!L->elem)exit(OVERFLOW);
	}
	memmove(L->elem[i], L->elem[i - 1], (L->len - i + 1) * sizeof(ElemType));
	L->elem[i - 1] = e;
	L->len++;
	return OK;
}
ElemType ListDelete(SqList L, int i) {
	//删除第i个元素 返回其值
	if (i<1 || !L || i>L->len)return ERROR;
	ElemType e = L->elem[i - 1];
	memmove(L->elem + i - 1, L->elem + i, (L->len - i) * sizeof(ElemType));
	L->len--;
	return e;
}
SqList ClearList(SqList L) {
	if (!L)return ERROR;
	L->len = 0;
	return L;
}
Status ListEmpty(List L) {
	if (!L)return ERROR;
	if (L->len = 0)return TRUE;
	else
		return FALSE;
}
int ListLen(SqList L) {
	if (!L)return ERROR;
	return L->len;
}
int locateElem_Sq(SqList L, ElemType e, Status(*equal)(ElemType, ElemType)) {
//在顺序表L中查找并返回 第一个值与e满足compare()的元素的位序;若找不到 则返回0
	if (!L)return 0;
	int i = 1;
	ElemType* p = L->elem;
	while (i <= L->len && !equal(*p++, e))++i;
	if (i <= L->len)return i;
	else return 0;
}
SqList MergeList_Sq(SqList La, SqList Lb) {
	//已知顺序表La和Lb的元素按值非递减排列
	//归并La和Lb得到并返回新的顺序表Lc,Lc的元素也按值非递减排列
	SqList Lc = InitList(La->size + Lb->size, La->inc);
	int i = 0;
	int j = 0;
	int k = 0;
	while (i < La->len && j < Lb->len) {
		if (La->elem[i] <= Lb->elem[j]) {
			Lc->elem[k] = La->elem[i];
			i++;
		}
		else {
			Lc->elem[k] = Lb->elem[j];
			j++;
		}
		k++;
		Lc->len++;
	}
	if (j < Lb->len) {
		memcpy(Lc->elem + Lc->len, Lb->elem + j, sizeof(ElemType) * (Lb->len - j));
	}
	if (i < La->len) {
		memcpy(Lc->elem + Lc->len, La->elem + i, sizeof(ElemType) * (La->len - i));
	}
	return Lc;
}





