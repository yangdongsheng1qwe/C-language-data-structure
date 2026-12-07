#include<stdio.h>
int fei(int n);
int main() {
	int s;
	scanf_s("%d", &s);
	printf("%d\n",fei(s));
}
int fei(int n) {
	if (n == 0) {
		return 0;
	}
	if (n == 1)
		return 1;
	return fei(n - 1) + fei(n - 2);
}