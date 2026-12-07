#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define TRUE 1
#define FALSE 0
#define OK 1
#define ERROR 0
#define INFEASIBLE -1
#define OVERFLOW -2
//kmp算法设计 
//实现kmp算法 关键在于next 和 索引串的长度设置
//目前关于长度c语言采用了在首个字符进行附上int的操作
//但是我认为如果这样的活势必会失去大字符串的输入
//首先实现求next的代码函数
int* GetNext(char s[]){
	//这个next的求法我认为很值得一讲
	//next要实现的是在不等的情况下换到前一个的根你一样的字符串索引上
	//也就是说要满足P0P1...Pk-1 = Pj-k+i+1...Pj-1
	//在前一个的数的next的值已知的情况`
	//现在的next有两个情况
	//1.Pk==Pj 那么next的值也加一
	//2.不等的情况 next的值就不知道
	//这个时候要注意的是我所说的是第一次这个是最长的
	//那我们之后要想匹配就必须看next[k]是否相等
	//随后看next的不断循环
	int* next = (int*)malloc(sizeof(int) * (s[0] + 1));

	int i = 1, j = 0; next[1] = 0;
	while (i < s[0]) {
		if (s[i] == s[j] || j == 0) {
			++i; ++j; next[i] = j;
		}
		else {
			j = next[j];
			//i永远小于j注意
		}
	}
	return next;
}
//最后设计kmp'算法要与next紧密结合设计是最好的
//一定要要注意是从i=1开始的
int kmpstring(char S[], char t[]) {
	//S[]和t[]的第一个元素都是长度
	if (S[0] < t[0])
		return ERROR;
	//实现kmp算法
	//循环比较 设置两个指针分别指向 模式串和母串
	//相等就继续比较下去 不相等基就用next换下去
	int i = 1, j = 1;
	int* next = GetNext(t);
	while (j <= S[0] - t[0]+1 && i <= t[0]) {
		if (t[i] == S[j]||i==0) {
			i++;
			j++;
		}
		else {
			i = next[i];
		}
	}
	if (i > t[0])
		return j - t[0];
	else
		return ERROR;
}
int main() {
	// ====== 测试样例1（教材经典样例）======
	char S[100] = "ababcabcacbab";  //主串
	S[0] = strlen(S);
	char t[100] = "abcac";          //模式串
	t[0] = strlen(t);

	printf("主串：\n");
	for (int k = 1; k <= S[0]; k++)
		printf("%c", S[k]);
	printf("\n");

	printf("模式串：\n");
	for (int k = 1; k <= t[0]; k++)
		printf("%c", t[k]);
	printf("\n");

	int pos = kmpstring(S, t);
	if (pos != ERROR)
		printf("✅匹配成功，起始位置(从1开始)：%d\n", pos);
	else
		printf("❌匹配失败\n");

	return 0;
}
