#include"queue.h"

int main() {
	BitTree t = (BitTree)malloc(sizeof(BitNode));
	t = Inputtnultobit(t);
	Frontxuprint(t,visit);
	printf("\n");
	queue q = Initqueue();
	Enqueue(q, t);
	while (!Isemptyqueue(q)) {
		int l = (q->tail - q->head + size) % size;
		for (int i = 0; i < l; i++){
			if (q->arr[q->head + i]->lchild) {
				Enqueue(q, q->arr[q->head + i]->lchild);
			}
			if (q->arr[q->head + i]->rchild) {
				Enqueue(q, q->arr[q->head + i]->rchild);
			}
		}
		for (int i = 0; i < l; i++) {
			printf("%c ",dequeue(q)->data);
		}
		printf("\n");
	}
}