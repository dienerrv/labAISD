#include "tree.h"
#include <iostream>
#include <fstream>

bool correctString(string start) {
	int countOpen = 1, countClose = 0;
	if (start[0] != '(') return false;
	for (int i = 1; i < start.length();i++) {
		if (start[i] == '(') countOpen++;
		else if (start[i] == ')') countClose++;
		else if (isdigit(start[i]) || start[i] == ' ') {}
		else return false;
	}
	return (countOpen == countClose);
}

int main() {
	ifstream sf("inp.txt");
	string line;
	if (sf.is_open()) getline(sf, line);
	cout << "start line: " << line << endl << endl;

	if (correctString(line)) {
		RBTree a;
		Tree b;
		Array c;
		a.makeTree(line);
		b.makeTree(line);
		b.preOrder(&c, b.getRoot());
		cout << "Binary tree:" << endl;
		cout << "Pre-order: ";
		for (int i = 0; i < c.getSize();i++) {
			cout << c[i] << ' ';
		}
		cout << endl << endl;

		cout << "Red-Black tree:" << endl;
		c = a.preOrder();
		cout << "Pre-order: ";
		for (int i = 0; i < c.getSize();i++) {
			cout << c[i] << ' ';
		}
		cout << endl;
		c = a.inOrder();
		cout << "In-order: ";
		for (int i = 0; i < c.getSize();i++) {
			cout << c[i] << ' ';
		}
		cout << endl;
		c = a.postOrder();
		cout << "Post-order: ";
		for (int i = 0; i < c.getSize();i++) {
			cout << c[i] << ' ';
		}
		cout << endl;
		c = a.levelOrder();
		cout << "Level-order: ";
		for (int i = 0; i < c.getSize();i++) {
			cout << c[i] << ' ';
		}
	}

	cout << endl << endl << endl << endl << endl << endl << endl;
}