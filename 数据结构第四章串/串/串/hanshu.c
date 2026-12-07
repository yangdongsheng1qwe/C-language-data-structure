#include<stdio.h>
/// <summary>
/// 复制字符串
/// </summary>
/// <param name="s">复制的 首先必须保证长度要大于等于t</param>
/// <param name="t">被复制的</param>
void strcpy(char* s, char* t) {
	while (*s++ = *t++);
}
/// <summary>
/// 比较函数 S>=<t 
/// </summary>
/// <param name="s"></param>
/// <param name="t"></param>
/// <returns></returns>
int strcmp(char* s, char* t) {
	int i = 0;
	for (int i = 0; s[i] == t[i]; i++) 
		if (s[i] == '\0')return 0;
	return (int)(s[i] - t[i]);
}
int strcmp1(char* s, char* t) {
	for (; *s == *t; s++, t++)
		if (*s == '\0')return 0;
	return(int)*s - *t;
}


int main() {
	char* s = "12345";
	char* t = "2345";
	printf_s("%d", strcmp(s, t));
	return 0;
}