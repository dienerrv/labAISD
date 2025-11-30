#pragma once
#include <iostream>
#include <string>
#include "array.h"
using namespace std;

struct Node {
	Node* parent = nullptr;
	Node* right = nullptr;
	Node* left = nullptr;
	bool red = true;
	int data;
	void visit(Array* a) {
		a->pushBack(data);
	}
};

class Tree {
protected:
	Node* root;
public:
	Tree();
	Node* getRoot() {
		return root;
	}
	virtual void makeTree(string str);
	void preOrder(Array* a, Node* node);
};

class RBTree : public Tree {
private:
	Node* NIL;
	void rotateLeft(Node* x);
	void rotateRight(Node* x);
	bool balansed();
	void insert(int value);
	void fixInsert(Node* z);
	Node* minimum(Node* x);
	void preRecursive(Node* node, Array& a);
	void inRecursive(Node* node, Array& a);
	void postRecursive(Node* node, Array& a);
public:
	RBTree();
	Node* findElement(int data);
	void makeTree(string str) override;
	void transplant(Node* u, Node* v);
	void deleteNode(int data);
	void fixDelete(Node* x);
	Array preOrder();
	Array inOrder();
	Array postOrder();
	Array levelOrder();
};
