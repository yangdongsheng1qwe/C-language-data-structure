#include<stdio.h>
#include<stdbool.h>
#define LongError 0
#define LongErrorT 0
#define PreTheSame 1
#define Dreffient 1
#define NexTheSame 1
#define Invaild 0
bool ArrayCopy(int S[], int T[], int sn, int tn, int si, int tj, int k);

int main() {

}
int Cover(int S[], int T[], int sn, int tn, int si, int tj, int k) {
	//数组长度问题
	//1.被复制数组长度不足
	if (sn <= si + k) {
		return LongError;
	}
	//2.复制数组长度不足
	if (tn <= tj + k) {
		return LongErrorT;
	}
	if (S == T) {
		//复制数组在前
		if (tj < si) {
			Copy(S, T, sn, tn, si, tj, k);
			return PreTheSame;
		}
		else if (tj > si) {
			for (int i = k-1; i >= 0; i--) {
				T[tj + i] = S[si + i];
			}
			return NexTheSame;
		}
		else {
			return Invaild;
		}
	}
	else {
		ArrayCopy(S, T, sn, tn, si, tj, k);
		return Dreffient;
	}
}
bool ArrayCopy(int S[], int T[], int sn, int tn, int si, int tj, int k) {
	for (int i = 0; i < k; i++) {
	T[tj +i] = S[si+i];
	}
	return true;
}