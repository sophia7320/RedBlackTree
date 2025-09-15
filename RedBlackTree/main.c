/*
	红黑树实现；

	功能：
		创建；
		插入；
		删除；
		查询；
		遍历；

	private 模块：
		左旋
		右旋
		维护
*/

#include <stdlib.h>
#include <stdio.h>

struct RBtreeNode {
	int key;
	int value;
	int colour;

	struct RBtreeNode* parent;
	struct RBtreeNode* left;
	struct RBtreeNode* right;
};

struct queueNode {
	struct RBtreeNode* node;
	struct queueNode* next;
};

struct Queue {
	struct queueNode* head;
	struct queueNode* tail;
};

void Put(struct Queue* q, struct RBtreeNode* node) {
	struct queueNode* temp = (struct queueNode*)malloc(sizeof(struct queueNode));
	temp->next = NULL;
	temp->node = node;
	if (q->head == NULL && q->tail == NULL) {
		q->head = temp;
		q->tail = temp;
		return;
	}

	q->tail->next = temp;
	q->tail = temp;
	return;
}

struct RBtreeNode* Pop(struct Queue* q) {
	struct queueNode* temp = q->head;
	struct RBtreeNode* tnode;
	if (temp == NULL) return NULL;
	if (temp == q->tail) {
		q->head = NULL;
		q->tail = NULL;
		tnode = temp->node;
		free(temp);
		return tnode;
	}
	q->head = temp->next;
	tnode = temp->node;
	free(temp);
	return tnode;
}

struct Queue getQueue() {
	struct Queue t;
	t.head = NULL;
	t.tail = NULL;
	return t;
}

struct RBtreeNode* getNode(int key, int value) {
	struct RBtreeNode* temp = (struct RBtreeNode*)malloc(sizeof(struct RBtreeNode));
	temp->key = key;
	temp->value = value;
	temp->parent = NULL;
	temp->left = NULL;
	temp->right = NULL;
	temp->colour = 1;

	return temp;
}

void __LeftRotate(struct RBtreeNode* node) {
	struct RBtreeNode* p, * cur, * cen, * mid;
	cur = node;
	p = node->parent;
	cen = node->right;
	mid = node->right->left;

	if (p != NULL)
	{
		if (p->left == cur)
			p->left = cen;
		else
			p->right = cen;
	}

	cen->parent = p;
	cen->left = cur;

	cur->right = mid;
	cur->parent = cen;

	if (mid != NULL) mid->parent = cur;
}

void __RightRotate(struct RBtreeNode* node) {
	struct RBtreeNode* cur, * cen, * p, * mid;
	cur = node;
	cen = node->left;
	p = node->parent;
	mid = node->left->right;
	if (p != NULL)
	{
		if (p->left == cur)
			p->left = cen;
		else
			p->right = cen;
	}

	cen->parent = p;
	cen->right = cur;

	cur->parent = cen;
	cur->left = mid;

	if (mid != NULL)mid->parent = cur;

}

struct RBtreeNode* __getUncle(struct RBtreeNode* node) {
	struct RBtreeNode* cur = node;
	struct RBtreeNode* p = cur->parent, * gp = p->parent;
	if (p->key < gp->key) {
		return gp->right;
	}
	else {
		return gp->left;
	}
}

int __getColour(struct RBtreeNode* node) {
	if (node == NULL)
		return 0;
	else
		return node->colour;
}

void __fix_afterInsert(struct RBtreeNode** root, struct RBtreeNode* node) {
	struct RBtreeNode* cur = node;
	struct RBtreeNode* p = cur->parent;

	if (p == NULL) {
		if (cur->colour == 1) {
			cur->colour = 0;
			return;
		}
		else {
			return;
		}
	}

	if (cur->parent->colour == 0) {
		return;
	}

	struct RBtreeNode* ucl = __getUncle(cur), * gp = p->parent;
	if (__getColour(ucl)) {
		//ucl为红
		p->colour = 0;
		gp->colour = 1;
		ucl->colour = 0;
		__fix_afterInsert(root, gp);
		return;
	}
	else {
		//ucl为黑
		if (p->key < gp->key) { //大支方向
			if (cur->key < p->key) {//LL
				p->colour = 0;
				gp->colour = 1;
				__RightRotate(gp);
				if (p->parent == NULL) *root = p;
				return;
			}
			else {//LR
				__LeftRotate(p);
				cur->colour = 0;
				gp->colour = 1;
				__RightRotate(gp);
				if (cur->parent == NULL) *root = p;
				return;
			}
		}
		else {
			if (cur->key > p->key) {//RR
				p->colour = 0;
				gp->colour = 1;
				__LeftRotate(gp);
				if (p->parent == NULL) *root = p;
				return;
			}
			else {//RL
				__RightRotate(p);
				cur->colour = 0;
				gp->colour = 1;
				__LeftRotate(gp);
				if (cur->parent == NULL) *root = p;
				return;
			}
		}
	}
}

void Insert(struct RBtreeNode** root, int key, int value) {
	struct RBtreeNode* cur = *root, * p;

	if (cur == NULL) {
		struct RBtreeNode* t = getNode(key, value);
		*root = t;
		__fix_afterInsert(root, t);
		return;
	}

	do {
		p = cur;

		if (key > cur->key) cur = cur->right;
		else if (key < cur->key) cur = cur->left;
		else {
			cur->value = value;
			return;
		}
	} while (cur != NULL);

	struct RBtreeNode* t = getNode(key, value);
	cur = p;
	if (key > cur->key) cur->right = t;
	else if (key < cur->key) cur->left = t;
	t->parent = cur;
	__fix_afterInsert(root, t);
}

struct RBtreeNode* __getBro(struct RBtreeNode* cur) {
	struct RBtreeNode* p = cur->parent;
	if (cur->key < p->key)
		return p->right;
	else
		return p->left;
}

void __fix_afterDelete(struct RBtreeNode** root, struct RBtreeNode* node) {
	struct RBtreeNode* del = node, * p = node->parent;
	if (p == NULL) {
		del->colour = 0;
		return;
	}
	struct RBtreeNode* bro = __getBro(del);
	if (__getColour(bro)) {
		//兄弟为红
		p->colour = 1;
		bro->colour = 0;
		if (del->key < p->key)
			__LeftRotate(p);
		else
			__RightRotate(p);
		if (bro->parent == NULL) *root = bro;
		__fix_afterDelete(root, bro);
		return;
	}
	else {
		//兄弟为黑
		if (del->key < p->key) {
			if (__getColour(bro->right)) {//RR
				struct RBtreeNode* cid = bro->right;
				cid->colour = bro->colour;
				bro->colour = p->colour;
				p->colour = 0;
				__LeftRotate(p);
				if (bro->parent == NULL) *root = bro;
				return;
			}
			else if (__getColour(bro->left)) {
				struct RBtreeNode* cid = bro->left;
				cid->colour = p->colour;
				p->colour = 0;
				__RightRotate(bro);
				__LeftRotate(p);
				if (cid->parent == NULL) *root = cid;
				return;
			}
		}
		else {
			if (__getColour(bro->left)) {//LL
				struct RBtreeNode* cid = bro->left;
				cid->colour = bro->colour;
				bro->colour = p->colour;
				p->colour = 0;
				__RightRotate(p);
				if (bro->parent == NULL) *root = bro;
				return;
			}
			else if (__getColour(bro->right)) {
				struct RBtreeNode* cid = bro->right;
				cid->colour = p->colour;
				p->colour = 0;
				__LeftRotate(bro);
				__RightRotate(p);
				if (cid->parent == NULL) *root = cid;
				return;
			}
		}
		bro->colour = 1;
		__fix_afterDelete(root, p);
		return;
	}
}

void __remove(struct RBtreeNode** root, struct RBtreeNode* node) {
	struct RBtreeNode* cur = node, * p = cur->parent;

	if (p == NULL && cur->right == NULL && cur->left == NULL) {//只有一个节点
		*root = NULL;
		free(cur);
		return;
	}

	if (p == NULL) {
		struct RBtreeNode* cid;
		if (cur->right != NULL)
			cid = cur->right;
		else
			cid = cur->left;
		cid->parent = NULL;
		cid->colour = 0;
		*root = cid;
		free(cur);
		return;
	}


	if (cur->colour == 1) {//红色直删
		if (cur->key < p->key) {
			p->left = NULL;
		}
		else {
			p->right = NULL;
		}
		free(cur);
		return;
	}

	if (cur->right != NULL) {
		struct RBtreeNode* cid = cur->right;//cid必为红
		if (cur->key < p->key) {
			p->left = cid;
		}
		else {
			p->right = cid;
		}
		cid->colour = 0;
		cid->parent = p;
		if (cid->parent == NULL);
		free(cur);
		return;
	}

	if (cur->left != NULL) {
		struct RBtreeNode* cid = cur->left;//cid必为红
		if (cur->key < p->key) {
			p->left = cid;
		}
		else {
			p->right = cid;
		}
		cid->colour = 0;
		cid->parent = p;
		free(cur);
		if (cid->parent == NULL);
		return;
	}

	//无孩黑子
	if (cur->key < p->key) {
		p->left = NULL;
	}
	else {
		p->right = NULL;
	}
	__fix_afterDelete(root, cur);
	free(cur);
	return;
}

struct RBtreeNode* __getSuccessor(struct RBtreeNode* cur) {
	struct RBtreeNode* t = cur->right;
	while (t->left != NULL) t = t->left;
	return t;
}

void Delete(struct RBtreeNode** root, int key) {
	struct RBtreeNode* t = *root;
	while (t->key != key) {
		if (key > t->key)
			t = t->right;
		else
			t = t->left;
		if (t == NULL)
			return;
	}

	if (t->left != NULL && t->right != NULL) {
		struct RBtreeNode* suc = __getSuccessor(t);
		t->key = suc->key;
		t->value = suc->value;

		__remove(root, suc);
		return;
	}

	__remove(root, t);
	return;
}

struct RBtreeNode* Search(struct RBtreeNode** root, int key) {
	struct RBtreeNode* t = *root;
	while (t->key != key) {
		if (key > t->key) t = t->right;
		else t = t->left;
		if (t == NULL) return NULL;
	}

	return t;
}

void rbtPrint(struct RBtreeNode** root) {
	if (*root == NULL) return;

	rbtPrint(&(*root)->left);
	printf("%d ", (*root)->key);
	rbtPrint(&(*root)->right);
}

void LevelOrderPrint(struct RBtreeNode** root) {
	struct RBtreeNode* t = *root;
	struct Queue q = getQueue();

	Put(&q, t);
	while (q.head != NULL) {
		t = Pop(&q);
		printf("%d ", t->key);
		if (t->left != NULL) Put(&q, t->left);
		if (t->right != NULL) Put(&q, t->right);
	}

	return;
}

int main() {
	struct RBtreeNode* root = NULL;
	//int test[10] = { 17,18,23,34,27,15,9,6,8,5 };
	int test[12] = { 18,25,15,6,13,37,27,17,34,9,10,23 };
	for (int i = 0; i < 12; i++) Insert(&root, test[i], 0);
	rbtPrint(&root);//中序遍历
	printf("\nroot->key=%d", root->key);
	printf("\n");
	LevelOrderPrint(&root);
	printf("\n");

	for (int i = 0; i < 12; i++)
	{
		int n = (i + 4) % 12;
		printf("删除%d\n", test[n]);
		Delete(&root, test[n]);
		rbtPrint(&root);
		printf("\n");
	}
	return 0;
}