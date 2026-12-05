#include<iostream>
using namespace std;

int rotations = 0;

class Node {
public:
	int data, height;
	Node* left;
	Node* right;

	Node(int d) {
		data = d;
		height = 1;
		left = right = NULL;
	}
};

class AVL {
public:
	int height(Node* n) {
		if(n == NULL) {
			return 0;
		}
		return n->height;
	}

	int balance(Node* n) {
		if(n == NULL) {
			return 0;
		}
		return height(n->left) - height(n->right);
	}

	Node* rotateRight(Node* y) {
		Node* x = y->left;
		y->left = x->right;
		x->right = y;
		y->height = 1 + (height(y->left) > height(y->right) ? height(y->left) : height(y->right));
		x->height = 1 + (height(x->left) > height(x->right) ? height(x->left) : height(x->right));
		rotations++;
		return x;
	}

	Node* rotateLeft(Node* x) {
		Node* y = x->right;
		x->right = y->left;
		y->left = x;
		x->height = 1 + (height(x->left) > height(x->right) ? height(x->left) : height(x->right));
		y->height = 1 + (height(y->left) > height(y->right) ? height(y->left) : height(y->right));
		rotations++;
		return y;
	}

	Node* rebalance(Node* root) {
		root->height = 1 + (height(root->left) > height(root->right) ? height(root->left) : height(root->right));
		int bf = balance(root);

		if(bf > 1) {
			if(balance(root->left) >= 0) {
				cout << "LL rotation at " << root->data << endl;
				return rotateRight(root);
			}
			cout << "LR rotation at " << root->data << endl;
			root->left = rotateLeft(root->left);
			return rotateRight(root);
		}
		if(bf < -1) {
			if(balance(root->right) <= 0) {
				cout << "RR rotation at " << root->data << endl;
				return rotateLeft(root);
			}
			cout << "RL rotation at " << root->data << endl;
			root->right = rotateRight(root->right);
			return rotateLeft(root);
		}
		return root;
	}

	Node* insert(Node* root, int key) {
		if(root == NULL) {
			return new Node(key);
		}

		if(key < root->data) {
			root->left = insert(root->left, key);
		}
		else if(key > root->data) {
			root->right = insert(root->right, key);
		}
		else {
			cout << "Product id " << key << " already exists.\n";
			return root;
		}
		return rebalance(root);
	}

	Node* remove(Node* root, int key) {
		if(root == NULL) {
			cout << "Product id " << key << " not found." << endl;
			return root;
		}

		if(key < root->data) {
			root->left = remove(root->left, key);
		}
		else if(key > root->data) {
			root->right = remove(root->right, key);
		}
		else {
			if(root->left == NULL || root->right == NULL) {
				Node* child = (root->left != NULL) ? root->left : root->right;
				delete root;
				return child;
			}
			Node* succ = root->right;
			while(succ->left != NULL) {
				succ = succ->left;
			}
			root->data = succ->data;
			root->right = remove(root->right, succ->data);
		}
		return rebalance(root);
	}

	void printBalance(Node* root) {
		if(root == NULL) {
			return;
		}

		printBalance(root->left);
		cout << root->data << "(" << balance(root) << ") ";
		printBalance(root->right);
	}

	void display(Node* root, int before) {
		cout << "Root: " << root->data << endl;
		cout << "Height: " << height(root) << endl;
		cout << "Balance factors: ";
		printBalance(root);
		cout << endl;
		cout << "Rotations in this operation: " << rotations - before << endl;
		cout << "Total rotations: " << rotations << endl << endl;
	}
};

int main() {
	AVL tree;
	Node* root = NULL;
	int before;

	int initial[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
	for(int id : initial) {
		root = tree.insert(root, id);
	}
	cout << "After initial insertion" << endl;
	tree.display(root, 0);

	int ins1[] = {5, 15, 22, 27};
	for(int id : ins1) {
		before = rotations;
		cout << "Inserting " << id << endl;
		root = tree.insert(root, id);
		tree.display(root, before);
	}

	before = rotations;
	cout << "Deleting 80" << endl;
	root = tree.remove(root, 80);
	tree.display(root, before);

	int ins2[] = {90, 100};
	for(int id : ins2) {
		before = rotations;
		cout << "Inserting " << id << endl;
		root = tree.insert(root, id);
		tree.display(root, before);
	}

	int del[] = {70, 60};
	for(int id : del) {
		before = rotations;
		cout << "Deleting " << id << endl;
		root = tree.remove(root, id);
		tree.display(root, before);
	}
	return 0;
}