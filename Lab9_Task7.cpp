#include<iostream>
using namespace std;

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
		return x;
	}

	Node* rotateLeft(Node* x) {
		Node* y = x->right;
		x->right = y->left;
		y->left = x;
		x->height = 1 + (height(x->left) > height(x->right) ? height(x->left) : height(x->right));
		y->height = 1 + (height(y->left) > height(y->right) ? height(y->left) : height(y->right));
		return y;
	}

	Node* rebalance(Node* root) {
		root->height = 1 + (height(root->left) > height(root->right) ? height(root->left) : height(root->right));
		int bf = balance(root);
		cout << "Balance factor of " << root->data << " = " << bf << endl;

		if(bf > 1) {
			if(balance(root->left) >= 0) {
				cout << "LL rotation required at " << root->data << endl;
				return rotateRight(root);
			}
			cout << "LR rotation required at " << root->data << endl;
			root->left = rotateLeft(root->left);
			return rotateRight(root);
		}
		if(bf < -1) {
			if(balance(root->right) <= 0) {
				cout << "RR rotation required at " << root->data << endl;
				return rotateLeft(root);
			}
			cout << "RL rotation required at " << root->data << endl;
			root->right = rotateRight(root->right);
			return rotateLeft(root);
		}
		cout << "No rotation required at " << root->data << endl;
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
			cout << "Patient id " << key << " already exists.\n";
			return root;
		}
		return rebalance(root);
	}

	Node* remove(Node* root, int key) {
		if(root == NULL) {
			cout << "Patient id " << key << " not found." << endl;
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

	void inorder(Node* root) {
		if(root == NULL) {
			return;
		}

		inorder(root->left);
		cout << root->data << " ";
		inorder(root->right);
	}

	void levelOrder(Node* root) {
		if(root == NULL) {
			return;
		}

		Node* queue[100];
		int front = 0, rear = 0;
		queue[rear++] = root;

		while(front < rear) {
			Node* cur = queue[front++];
			cout << cur->data << " ";
			if(cur->left != NULL) {
				queue[rear++] = cur->left;
			}
			if(cur->right != NULL) {
				queue[rear++] = cur->right;
			}
		}
	}
};

int main() {
	AVL tree;
	Node* root = NULL;

	int ids[] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};
	for(int id : ids) {
		cout << "Inserting " << id << endl;
		root = tree.insert(root, id);
	}

	int del[] = {75, 65, 55};
	for(int id : del) {
		cout << "Deleting " << id << endl;
		root = tree.remove(root, id);
	}

	cout << "Final Inorder: ";
	tree.inorder(root);
	cout << endl;
	cout << "Final Level-order: ";
	tree.levelOrder(root);
	cout << endl;
	return 0;
}