#include<stdio.h>
#include<string.h>
//求next数组
int* Getnext(char* s) {
	int len = strlen(s);//注意s的首字母是他的长度
	int* next = (int*)malloc(sizeof(int) * len);
	int i = 1,j=0;
	next[0] = 0, next[1] = 0;
	while (i < len) {
		//if前面的相等的话 直接加1
		if (j == 0 || s[i] == s[j]) {
			++i, ++j;
			next[i] = j;
		}
		else {
			j = next[j];
		}
	}
	return next;
}
int kmp(char*main,char*zichuan) {
	int* next = Getnext(zichuan);
	int i = 1, j = 1;
	while (i <= (int)main[0] && j <= (int)zichuan[0]) {
		if (j==0|| main[i] == zichuan[j]) {
			i++, j++;
		}
		else {
			j = next[j];
		}
	}
	if (i <= (int)main[0])return i;
	return -1;
}