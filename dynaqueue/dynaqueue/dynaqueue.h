#ifndef DYNAQUEUE_H
#define DYNAQUEUE_H
#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#define beishu 2
#define NUM 20
typedef enum {
	WORD,        //一个单词（连同它右边的标点）
	PARAGRAPH    //空行：一段结束
}Wordtype;
typedef struct dynaword{
	Wordtype wordtype;
	char* strs;
	int len;  //单词的长度
	int size; //数组的尺寸
}dynaword,*pdynaword;
//初始化函数 先设置一个长度为20的单词
pdynaword initdynaword() {
	pdynaword p = (pdynaword)malloc(sizeof(dynaword));
	if (p == NULL)return NULL;
	p->len = 0;
	p->size = NUM;
	p->strs = (char*)malloc(sizeof(char) * p->size);
	if (p->strs == NULL) {
		free(p);
		return NULL;
	}
	p->strs[0] = '\0';
	return p;
}
//释放
void freedynaword(pdynaword p) {
	if (p == NULL)return;
	free(p->strs);
	free(p);
}
//判断这个是否为空
bool IsNullword(pdynaword p) {
	return p->len == 0;
}
//判断这个是否为满（还要给结尾的 '\0' 留一个位置）
bool IsFullword(pdynaword p) {
	return p->len + 1 >= p->size;
}
//读取每个字节
bool Enbyte(pdynaword p, char c) {
	if (IsFullword(p)) {
		p->size *= beishu;
		char* temp = (char*)realloc(p->strs, p->size * sizeof(char));
		if (temp == NULL)return false;
		p->strs = temp;
	}
	p->strs[p->len++] = c;
	p->strs[p->len] = '\0';
	return true;
}
//清空
int deword(pdynaword p) {
	if (IsNullword(p))return 1;
	p->len = 0;
	p->strs[0] = '\0';
	return 1;
}
//设计思想
//设计数组,每次读取一个单词 读取之后再输出之后再读入
//所以设计成动态数组
#endif
