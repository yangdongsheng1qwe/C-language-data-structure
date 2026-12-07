#include<stdio.h>

int main() {
	int X, Y, Z;
	scanf_s("%d %d %d", &X, &Y, &Z);
	if (X > Y) {
		if (X >= Z && Z > Y) {
			printf("%d %d %d", X, Z, Y);
		}
		else if (X > Z && Z <= Y) {
			printf("%d %d %d", X, Y, Z);
		}
		else {
			printf("%d %d %d", Z, X, Y);
		}
	}
	else {
		if (Y >= Z && Z > X) {
			printf("%d %d %d", Y, Z, X);
		}
		else if (Y > Z && Z <= X) {
			printf("%d %d %d", Y, X, Z);
		}
		else {
			printf("%d %d %d", Z, Y, X);
		}
	}
}