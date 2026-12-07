#include<stdio.h>
#include<string.h>
#include<stdbool.h>
#include<stdlib.h>
#define ERROR 0;
//链表 带头节点
typedef struct list {
	char* str;
	struct list *next;
}Set,*SetN;
//初始化链表
SetN NewSet() {
	SetN S = (SetN)malloc(sizeof(Set));
	S->next = NULL;
	return S;
}
//集合大小
// 判断集合有几个元素
int SetSize(SetN S) {
	int i = 0;
	while (S) {
		S = S->next;
		i++;
	}
	return i;
}
//清空集合
//free将所有空间都清空
int FreeSet(SetN S) {
	SetN P;
	while (S->next) {
		P = S->next;
		S->next = P->next;
		free(P);
	}
	free(S);
	return 1;
}
//添加元素
int AddSet(SetN S, char* str) {
	SetN S1 = (SetN)malloc(sizeof(Set));
	S1->str = str;
	S1->next = S->next;
	S->next = S1;
	return 0;
}
//成员是否存在判定
bool InSet(SetN S, char* str) {
	S = S->next;
	while (S) {
		if (strcmp(S->str, str)) {
			return true;
		}
		S = S->next;
	}
	return false;
}

//删除给定元素
//判断集合是否有 元素是否有 
int DelSet(SetN S, char* str) {
	SetN  P = S;
	S = S->next;
	while (S) {
		if (strcmp(S->str, str)) {
			P->next = S->next;
			free(S);
			return 1;
		}
		S = S->next;
		P = P->next;
	}
	return ERROR;
}
//看一个集合元素在另一个是否出现 s1子集
//分为两种情况 一种集合大小一样 直接随便比 一个比小的
bool SonSet(SetN S1, SetN S2) {
	S1 = S1->next;
	while (S1) {
		if (!InSet(S2, S1->str)) {
			return ERROR;
		}
		S1 = S1->next;
	}
	return true;
}
//深拷贝函数 复制集合
SetN DcpySet(SetN S) {
	SetN S1 = NewSet();
	S = S->next;
	while (S) {
		AddSet(S1, S->str);
		S = S->next;
	}
	return S1;
}
//两个集合并
//把一个集合的元素直接添加到另一个集合
//子集的话就不用 
SetN UnSet(SetN S1, SetN S2) {
	if (!S1)return DcpySet(S2);
	if (!S2)return DcpySet(S1);
	if (SonSet(S1, S2))return DcpySet(S2);
	if (SonSet(S2, S1))return DcpySet(S1);
	SetN S = DcpySet(S1);
	S2 = S2->next;
	while (S2) {
		if (!InSet(S, S2->str)) {
			AddSet(S, S2->str);
		}
		S2 = S2->next;
	}
	return S;
}
//两个集交
//看子集先看谁是子集 
//不是 删元素
SetN Interset(SetN S1, SetN S2) {
	if (SonSet(S1, S2))return DcpySet(S1);
	if (SonSet(S2, S1))return DcpySet(S2);
	SetN S = DcpySet(S1);
	S2 = S2->next;
	while(S2){
		if (InSet(S, S2->str)) {
			DelSet(S, S2->str);
		}
		S2 = S2->next;
	}
}
//差集 S1是A
//看子集 双方只要有子集就是空集
//先并集 在交集 然后在删
SetN DifSet(SetN S1, SetN S2) {
	SetN S = DcpySet(S1);
	S2 = S2->next;
	while (S2) {
		if (InSet(S, S2->str)) {
			DelSet(S, S2->str);
		}
		S2 = S2->next;
	}
	return S;
}
//打印函数
int PriSet(SetN S) {
	printf_s("{");
	S = S->next;
	while (S->next) {
		printf_s("%s,", S->str);
		S = S->next;
	}
	printf_s("%s }", S->str);
}
int main() {
	SetN S = NewSet();
	AddSet(S, "jim");
	AddSet(S, "jim1");
	AddSet(S, "jim2");
	AddSet(S, "jim3");
	AddSet(S, "jim4");
	AddSet(S, "jim5");
	PriSet(S);
	SetN S1 = NewSet();
	AddSet(S1, "jim");
	AddSet(S1, "jim7");
	AddSet(S1, "jim1");
	PriSet(UnSet(S, S1));
	PriSet(Interset(S, S1));
	PriSet(DifSet(S, S1));
}