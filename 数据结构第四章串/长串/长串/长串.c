#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define ERROR -1
typedef int Status;
//长串的存储表示
typedef struct {
	char* sv; //串值数组
	int len;  //串的长度 串值的字符个数
	int size; //容量 sv数组的长度-1
}*LStr;
const int INC = 2;
//构建并返回一个其值有c串cs复制的长串
LStr LStrNew(char* cs) {
	char* c = cs;
	LStr L = (LStr)malloc(sizeof(*L));
	L->len = 0;
	for (; *c++; L->len++);
	L->size = L->len;
	L->sv = (char*)malloc(sizeof(char) * (L->size + 1));
	memcpy(L->sv, cs, L->len);
	*(L->sv + L->len) = '\0';
	return L;
}
//返回s的字符个数 即串的长度
int LStrLen(LStr S) {
	if (!S)return ERROR;
	return S->len;
}
//比较 返回值
int LStrCmp(LStr S,LStr T) {
	int i = 0;
	for (; S->sv[i] == T->sv[i]; i++)
		if (S->sv[i] == '\0')return 0;
	return S->sv[i] - T->sv[i];
}
//回收S 销毁内存
LStr LStrFree(LStr S) {
	free(S->sv);
	free(S);
	return NULL;
}
/// <summary>
/// 复制函数
/// </summary>
/// <param name="S1"></param>
/// <param name="pos1">从1开始</param>
/// <param name="S2"></param>
/// <param name="pos2">从1开始</param>
/// <param name="len"></param>
/// <returns></returns>
int LStrcpy(LStr S1, int pos1,LStr S2,int pos2,int len) {
	if (!S1 || !S2)return ERROR;
	if (pos1<=0 || pos2<=0 || pos2>S2->len)return ERROR;
	if (S2->len < pos2 + len-1)return ERROR;//S2根本没有这么多元素复制
	if(S1->size - pos1 + 1 < len)//S1长度不足
	{
		if (S1->size == 0)
			S1->size = 1;
		while (S1->size - pos1 + 1 < len) {
			S1->size *= INC;
		}
		if(!(S1->sv = realloc(S1->sv, sizeof(char)*(S1->size+1))))exit(-1);
	}
	memmove(S1->sv + pos1-1, S2->sv + pos2-1, len);
	S1->len = pos1 + len - 1;
	return 1;
}
//返回由S1和S2连接成的新串
LStr LStrConcat(LStr S1, LStr S2) {
	if (!S1 || !S2)return NULL;
	LStr L;
	if(!(L = (LStr)malloc(sizeof(*L))))exit(-1);
	L->size = L->len = S1->len + S2->len;
	if(!(L->sv = (char*)malloc(sizeof(char) * (L->len + 1))))exit(-1);
	LStrcpy(L, 1, S1, 1, S1->len);
	LStrcpy(L, S1->len+1, S2, 1, S2->len);
	L->sv[L->len] = '\0';
	return L;
}
//返回S第pos个字符起长度为len的子串
LStr LStrSub(LStr S, int pos, int len) {
	if (pos <= 0 || pos > S->len || len < 0||len>LStrLen(S)-pos+1)return ERROR;
	LStr L;
	if (!(L = (LStr)malloc(sizeof(*L))))exit(-1);
	L->len = len;
	L->size = L->len;
	L->sv = (char*)malloc(sizeof(char) * (L->size + 1));
	LStrcpy(L, 1, S, pos, L->len);
	L->sv[L->len] = '\0';
	return L;
}
//用c串覆盖s中第pos个字符起的串值
LStr StrAssign(LStr S, int pos, char* cs) {
	LStr CS = LStrNew(cs);
	LStrcpy(S, pos, CS, 1, CS->len);
	S->sv[S->len] = '\0';
	return S;
}
//在S的第pos个字符前插入C串cs
Status LStrInsert(LStr S, int pos, char* cs) {
	
	LStr CS = LStrNew(cs);
	LStrcpy(S, pos + CS->len, S, pos, S->len - pos + 1);
	int oldlen = S->len;
	LStrcpy(S, pos, CS, 1, CS->len);
	S->len = oldlen;
	S->sv[S->len] = '\0';
	return 1;
}
//删除S第pos个字符起的n个字符
Status LStrDelete(LStr S, int pos, int n) {
	if (!S)return ERROR;
	if (pos<0||pos + n - 1 > S->len)return ERROR;
	if (n <= 0)return ERROR;
	if (LStrcpy(S, pos, S, pos + n, S->len - pos - n + 1)==-1)
		S->len -= n;
	S->sv[S->len] = '\0';
	return 1;
}
