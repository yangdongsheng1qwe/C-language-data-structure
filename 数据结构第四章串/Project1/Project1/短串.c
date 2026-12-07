#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAXSIZE 254
#define OK 1
#define ERROR 0
typedef int Status;
typedef char* SStr;
/// <summary>///初始化短串 /// </summary>
///<param name="len">短串的长度（254）</param>
/// <returns></returns>
SStr allocSStr(int len){
	len = len  > MAXSIZE ? MAXSIZE : len;
	SStr s;
	if (s = (SStr)calloc(len + 2, sizeof(char)))exit(-1);
	s[0] = len;
	s[len + 1] = '\0';
	return s;
}
/// <summary>
/// 构建串实现
/// </summary>
/// <param name="cs">要复制的串</param>
/// <returns></returns>
SStr SStrnew(char* cs) {
	int cslen; char *c;
	for (cslen =0 ,c = cs; *cs++; cslen++);
	SStr S = allocSStr(cslen);
	if ((int)S[0] > 0)memcpy(S + 1, cs, (int)S[0]);
	S[1 + S[0]] = '\0'; return S;
}
/// <summary>
/// 求子串 
/// </summary>
/// <param name="S">要被复制的短串（这个只有构建的数据结构才可以）</param>
/// <param name="pos">从第pos个字符</param>
/// <param name="len">复制长度</param>
/// <returns>返回子串</returns>
SStr SStrsub(SStr S, int pos, int len) {
	//排除某些意外情况
	if (pos<1 || !S || pos>S[0])return NULL;
	//求子串首先要构建一个串len要符合短串
	//复制长串必须看从pos能复制到len个字符吗 复制到尽头就不复制了
	len = (int)S[0] - pos + 1 < len ? (int)S[0] - pos + 1 : len;
	SStr sub = allocSStr(len);
	memcpy(sub+1, S + pos, len);
	return sub;
}
/// <summary>
/// 留子串实现将S变为只有这部分的子串
/// </summary>
/// <param name="S"></param>
/// <param name="a">开始位置</param>
/// <param name="b">结束位置</param>
/// <returns>处理状态</returns>
Status SStrRange(SStr S, int a, int b) {
	//a<b a>=1 b<=S[0]
	if (a > b || a<1 || b>S[0])return ERROR;
	//实现这个
	//个人想法：直接复制创造子串 销毁原串最后再赋值到S上 很简单基于现有函数
	//实际上直接复制到开头
	S[0] = b - a + 1;
	memcpy(S + 1, S + a, (int)S[0]);
	S[1 + S[0]] = '\0';
	return OK;
}
SStr SStrConcat(SStr S1, SStr S2)
{	SStr T;
if ((int)S1[0] < MAXSIZE) {
	int t = (int)S2[0] + S1[0];
	if (t < MAXSIZE) {
		T = allocSStr(t);
		memcpy(T+1, S1+1, (int)S1[0]);
		memcpy(T+1+(int)S1[0], S2+1, (int)S2[0]);
	}
	else {
		T = allocSStr(MAXSIZE);
		memcpy(T + 1, S1 + 1, (int)S1[0]);
		memcpy(T + (int)S1[0], S2 + 1, MAXSIZE - S1[0]);
	}
}
else
T = SStrsub(S1, 1, S1[0]);
	return T;
}

/// <summary>
/// 销毁s释放内存
/// </summary>
/// <param name="s"></param>
/// <returns></returns>
SStr SStrFree(SStr s) {
	free(s);
	return NULL;
}