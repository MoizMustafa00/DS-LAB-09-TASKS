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
			cout << "IP id " << key << " already exists.\n";
			return root;
		}
		return rebalance(root);
	}

	Node* search(Node* root, int key) {
		if(root == NULL || root->data == key) {
			return root;
		}
		if(key < root->data) {
			return search(root->left, key);
		}
		return search(root->right, key);
	}

	Node* remove(Node* root, int key) {
		if(root == NULL) {
			cout << "IP id " << key << " not found." << endl;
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

	void getLeaves(Node* root, int leaves[], int &count) {
		if(root == NULL) {
			return;
		}

		getLeaves(root->left, leaves, count);
		if(root->left == NULL && root->right == NULL) {
			leaves[count++] = root->data;
		}
		getLeaves(root->right, leaves, count);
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

	int ids[] = {40, 20, 60, 10, 30, 50, 70, 25, 35};
	for(int id : ids) {
		root = tree.insert(root, id);
	}
	cout << "Initial Tree: ";
	tree.inorder(root);
	cout << endl;

	int keys[] = {25, 55, 70};
	for(int k : keys) {
		if(tree.search(root, k) != NULL) {
			cout << k << " found in the tree." << endl;
		}
		else {
			cout << k << " not found in the tree." << endl;
		}
	}

	cout << "Deleting root " << root->data << endl;
	root = tree.remove(root, root->data);
	cout << "New root: " << root->data << endl;

	int more[] = {15, 5, 65, 75, 80};
	for(int id : more) {
		cout << "Inserting " << id << endl;
		root = tree.insert(root, id);
	}
	cout << "Tree before leaf deletion: ";
	tree.inorder(root);
	cout << endl;

	int leaves[100];
	int count = 0;
	tree.getLeaves(root, leaves, count);
	cout << "Leaf nodes: ";
	for(int i = 0; i < count; i++) {
		cout << leaves[i] << " ";
	}
	cout << endl;

	for(int i = 0; i < count; i++) {
		if(leaves[i] > 60) {
			cout << "Deleting leaf " << leaves[i] << endl;
			root = tree.remove(root, leaves[i]);
		}
	}

	cout << "Final Inorder: ";
	tree.inorder(root);
	cout << endl;
	cout << "Final Level-order: ";
	tree.levelOrder(root);
	cout << endl;
	cout << "Height: " << tree.height(root) << endl;

	count = 0;
	tree.getLeaves(root, leaves, count);
	cout << "Final leaf nodes: ";
	for(int i = 0; i < count; i++) {
		cout << leaves[i] << " ";
	}
	cout << endl;
	return 0;
}