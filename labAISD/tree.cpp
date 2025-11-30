#include "tree.h"
#include "queue.h"
#include <iostream>

//     ============================================================   Just tree   ============================================================
Tree::Tree() {
	root = new Node;
	root->data = 0;
	root->left = nullptr;
	root->right = nullptr;
	root->parent = nullptr;
}

void Tree::makeTree(string str) {
	root = new Node;
	unsigned curr = 1;
	Node* temp = root;
	while (curr != str.size()) {
		if (str[curr] == '(') {
			if (temp->left != nullptr) {
				temp->right = new Node;
				temp->right->parent = temp;
				temp = temp->right;
			}
			else {
				temp->left = new Node;
				temp->left->parent = temp;
				temp = temp->left;
			}
			curr++;
		}
		else if (str[curr] == ')') {
			temp = temp->parent;
			curr++;
		}
		else if (isdigit(str[curr])) {
			int a = str[curr] - '0';
			curr++;
			while (isdigit(str[curr])) {
				a = a * 10 + (str[curr] - '0');
				curr++;
			}
			temp->data = a;
		}
		else if (str[curr] == ' ') {
			curr++;
		}
	}
}

void Tree::preOrder(Array* a, Node* node) {
	if (node == nullptr) return;
	node->visit(a);
	preOrder(a, node->left);
	preOrder(a, node->right);
}

//     ============================================================   RBTree   ============================================================

void RBTree::rotateLeft(Node* x) {
	Node* y = x->right;
	x->right = y->left;
	if (y->left != NIL) {
		y->left->parent = x;
	}
	y->parent = x->parent;
	if (x->parent == nullptr) {
		root = x;
	}
	else if (x->parent->left == x) {
		x->parent->left = y;
	}
	else {
		x->parent->right = y;
	}
	y->left = x;
	x->parent = y;
}

void RBTree::rotateRight(Node* x) {
	Node* y = x->left;
	x->left = y->right;
	if (y->right != NIL) y->right->parent = x;
	y->parent = x->parent;
	if (x->parent == nullptr)
		root = y;
	else if (x->parent->left == x)
		x->parent->left = y;
	else
		x->parent->right = y;
	y->right = x;
	x->parent = y;
}

void RBTree::insert(int value) {
	Node* z = new Node;
	z->data = value;
	z->left = NIL;
	z->right = NIL;
	Node* x = root;
	Node* y = nullptr;
	while (x != NIL) {
		y = x;
		if (z->data < x->data) x = x->left;
		else x = x->right;
	}
	x->parent = y;
	if (y == nullptr) {
		root = z;
	}
	else if (z->data < y->data) {
		y->left = z;
	}
	else {
		y->right = z;
	}
	fixInsert(z);
}

void RBTree::fixInsert(Node* z) {
	while (z->parent && z->parent->red) {
		if (z->parent == z->parent->parent->left) {
			Node* y = z->parent->parent->left;
			if (y->red) {
				z->parent->red = false;
				y->red = false;
				z->parent->parent->red = true;
				z = z->parent->parent;
			}
			else {
				if (z == z->parent->right) {
					z = z->parent;
					rotateLeft(z);
				}
				z->parent->red = false;
				z->parent->parent->red = true;
				rotateRight(z->parent->parent);
			}
		}
		else {
			Node* y = z->parent->parent->right;
			if (y->red) {
				z->parent->red = false;
				y->red = false;
				z->parent->parent->red = true;
				z = z->parent->parent;
			}
			else {
				if (z == z->parent->left) {
					z = z->parent;
					rotateRight(z);
				}
				z->parent->red = false;
				z->parent->parent->red = true;
				rotateLeft(z->parent->parent);
			}
		}
	}
	root->red = false;
}

Node* RBTree::minimum(Node* x) {
	while (x->left != NIL) {
		x = x->left;
	}
	return x;
}

RBTree::RBTree() :Tree() {
	NIL = new Node;
	NIL->red = false;
	root = NIL;
}

Node* RBTree::findElement(int data) {
	Node* z = root;
	while (z != nullptr && z->data != data) {
		if (data < z->data) z = z->left;
		else z = z->right;
	}
	if (z == nullptr) return nullptr;
}

void RBTree::makeTree(string str) {
	Tree temp;
	temp.makeTree(str);
	Array a;
	temp.preOrder(&a, temp.getRoot());

	root->left = root->right = root->parent = NIL;

	for (int i = 0;i < a.getSize();i++) {
		insert(a[i]);
	}
}

void RBTree::transplant(Node* u, Node* v) {
	if (u->parent == nullptr) {
		root = v;
	}
	else if (u == u->parent->left) {
		u->parent->left = v;
	}
	else {
		u->parent->right = v;
	}

	if (v != nullptr) {
		v->parent = u->parent;
	}
}

void RBTree::fixDelete(Node* x) {
	while (x == NIL && !x->red && x != root) {
		if (x = x->parent->left) {
			Node* w = x->parent->right;
			if (w->red) {
				w->red = false;
				w->parent->red = true;
				rotateLeft(x->parent);
				w = x->parent->right;
			}
			if ((w->left == nullptr || !w->left->red) && (w->right == nullptr || !w->right->red)) {
				w->red = true;
				x = x->parent;
			}
			else {
				if (w->right == nullptr || !w->right->red) {
					if (w->left) w->left->red = false;
					w->red = true;
					rotateRight(w);
					w = x->parent->right;
				}
				w->red = x->parent->red;
				x->parent->red = false;
				if (w->right) w->right->red = false;
				rotateLeft(x->parent);
				x = root;
			}
		}
		else {
			Node* w = x->parent->left;
			if (w->red) {
				w->red = false;
				x->parent->red = true;
				rotateRight(x->parent);
				w = x->parent->left;
			}
			if ((w->left == nullptr || !w->left->red) && (w->right == nullptr || !w->right->red)) {
				w->red = true;
				x = x->parent;
			}
			else {
				if (w->left == nullptr || !w->left->red) {
					if (w->right) w->right->red = false;
					w->red = true;
					rotateLeft(w);
					w = x->parent->left;
				}
				w->red = x->parent->red;
				x->parent->red = false;
				if (w->left) w->left->red = false;
				rotateRight(x->parent);
				x = root;
			}
		}
	}
	if (x) x->red = false;
}

void RBTree::deleteNode(int data) {
	Node* z = root;

	while (z != nullptr && z->data != data) {
		if (data < z->data) z = z->left;
		else z = z->right;
	}
	if (z == nullptr) return;

	Node* y = z;
	Node* x = NIL;
	bool yOrigColor = y->red;

	if (z->left == nullptr) {
		x = z->right;
		transplant(z, z->right);
	}
	else if (z->right == nullptr) {
		x = z->left;
		transplant(z, z->left);
	}
	else {
		y = minimum(z->right);
		yOrigColor = y->red;
		x = y->right;
		if (y->parent = z) {
			if (x) x->parent = z;
		}
		else {
			transplant(y, y->right);
			y->right = z->right;
			y->right->parent = y;
		}
		transplant(z, y);
		y->left = z->left;
		y->left->parent = y;
		y->red = z->red;
	}
	delete z;
	if (!yOrigColor) fixDelete(x);
}

//     ============================================================   traversals   ============================================================
/*     A
	  / \               Pre-order
	 B   C             A-B-D-E-C-F
	/ \   \          root->left->right
   D   E   F
*/
void RBTree::preRecursive(Node* node, Array& a) {
	if (node == NIL) return;
	a.pushBack(node->data);
	preRecursive(node->left, a);
	preRecursive(node->right, a);
}

Array RBTree::preOrder() {
	Array a;
	preRecursive(root, a);
	return a;
}

/*     A
	  / \                In-order
	 B   C              D-B-E-A-C-F
	/ \   \          left->root->right
   D   E   F
*/
void RBTree::inRecursive(Node* node, Array& a) {
	if (node == NIL) return;
	inRecursive(node->left, a);
	a.pushBack(node->data);
	inRecursive(node->right, a);
}

Array RBTree::inOrder() {
	Array a;
	inRecursive(root, a);
	return a;
}

/*     A
	  / \               Post-order
	 B   C              D-E-B-F-C-A
	/ \   \          left->right->root
   D   E   F
*/
void RBTree::postRecursive(Node* node, Array& a) {
	if (node == NIL) return;
	postRecursive(node->left, a);
	postRecursive(node->right, a);
	a.pushBack(node->data);
}

Array RBTree::postOrder() {
	Array a;
	postRecursive(root, a);
	return a;
}

/*     A
	  / \               Level-order
	 B   C              A-B-C-D-E-F
	/ \   \          left->right->root
   D   E   F
*/
Array RBTree::levelOrder() {
	Array a;
	Queue queue;
	Node* node = root;
	Node* curr;
	queue.add(node);

	while (!queue.isEmpty()) {
		curr = queue.push();
		if (curr != NIL) curr->visit(&a);
		if (curr->left != NIL) queue.add(curr->left);
		if (curr->right != NIL) queue.add(curr->right);
	}
	return a;
}