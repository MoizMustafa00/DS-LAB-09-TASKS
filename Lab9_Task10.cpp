#include<iostream>
using namespace std;

class Node {
public:
	int data;
	Node* left;
	Node* right;

	Node(int d) {
		data = d;
		left = right = NULL;
	}
};

class BST {
public:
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
			cout << "Id " << key << " already exists.\n";
		}
		return root;
	}

	int height(Node* root) {
		if(root == NULL) {
			return 0;
		}
		int l = height(root->left);
		int r = height(root->right);
		return 1 + (l > r ? l : r);
	}

	int balance(Node* root) {
		if(root == NULL) {
			return 0;
		}
		return height(root->left) - height(root->right);
	}

	int countNodes(Node* root) {
		if(root == NULL) {
			return 0;
		}
		return 1 + countNodes(root->left) + countNodes(root->right);
	}

	void compress(Node* root, int count) {
		Node* scanner = root;
		for(int i = 0; i < count; i++) {
			Node* child = scanner->right;
			scanner->right = child->right;
			scanner = scanner->right;
			child->right = scanner->left;
			scanner->left = child;
		}
	}

	Node* convertToAVL(Node* root) {
		if(root == NULL) {
			return root;
		}

		Node* dummy = new Node(0);
		dummy->right = root;

		Node* tail = dummy;
		Node* rest = tail->right;
		while(rest != NULL) {
			if(rest->left == NULL) {
				tail = rest;
				rest = rest->right;
			}
			else {
				Node* temp = rest->left;
				rest->left = temp->right;
				temp->right = rest;
				rest = temp;
				tail->right = temp;
			}
		}

		int n = countNodes(dummy->right);
		int m = 1;
		while(m * 2 <= n + 1) {
			m = m * 2;
		}
		m = m - 1;

		compress(dummy, n - m);
		while(m > 1) {
			m = m / 2;
			compress(dummy, m);
		}

		Node* newRoot = dummy->right;
		delete dummy;
		return newRoot;
	}

	void printBalance(Node* root) {
		if(root == NULL) {
			return;
		}

		printBalance(root->left);
		cout << root->data << "(" << balance(root) << ") ";
		printBalance(root->right);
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

	void collect(Node* root, int arr[], int &count) {
		if(root == NULL) {
			return;
		}

		collect(root->left, arr, count);
		arr[count++] = root->data;
		collect(root->right, arr, count);
	}

	bool isSorted(Node* root) {
		int arr[100];
		int count = 0;
		collect(root, arr, count);
		for(int i = 1; i < count; i++) {
			if(arr[i - 1] >= arr[i]) {
				return false;
			}
		}
		return true;
	}

	bool isAVL(Node* root) {
		if(root == NULL) {
			return true;
		}
		int bf = balance(root);
		if(bf < -1 || bf > 1) {
			return false;
		}
		return isAVL(root->left) && isAVL(root->right);
	}

	bool contains(Node* root, Node* target) {
		if(root == NULL) {
			return false;
		}
		if(root == target) {
			return true;
		}
		return contains(root->left, target) || contains(root->right, target);
	}
};

int main() {
	BST bst;
	Node* root = NULL;

	int ids[] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};
	int n = 10;
	Node* original[10];

	for(int i = 0; i < n; i++) {
		root = bst.insert(root, ids[i]);
	}

	for(int i = 0; i < n; i++) {
		Node* cur = root;
		while(cur->data != ids[i]) {
			cur = (ids[i] < cur->data) ? cur->left : cur->right;
		}
		original[i] = cur;
	}

	cout << "BST Inorder: ";
	bst.inorder(root);
	cout << endl;
	cout << "BST Level-order: ";
	bst.levelOrder(root);
	cout << endl;
	cout << "BST Height: " << bst.height(root) << endl;
	cout << "BST Balance factors: ";
	bst.printBalance(root);
	cout << endl << endl;

	root = bst.convertToAVL(root);

	cout << "AVL Inorder: ";
	bst.inorder(root);
	cout << endl;
	cout << "AVL Level-order: ";
	bst.levelOrder(root);
	cout << endl;
	cout << "AVL Height: " << bst.height(root) << endl;
	cout << "AVL Balance factors: ";
	bst.printBalance(root);
	cout << endl << endl;

	if(bst.isSorted(root)) {
		cout << "Inorder is sorted." << endl;
	}
	else {
		cout << "Inorder is not sorted!" << endl;
	}

	if(bst.isAVL(root)) {
		cout << "Every node has balance factor -1, 0 or 1." << endl;
	}
	else {
		cout << "Tree is not balanced!" << endl;
	}

	bool preserved = (bst.countNodes(root) == n);
	for(int i = 0; i < n; i++) {
		if(!bst.contains(root, original[i]) || original[i]->data != ids[i]) {
			preserved = false;
		}
	}
	if(preserved) {
		cout << "All original nodes are preserved." << endl;
	}
	else {
		cout << "Original nodes are not preserved!" << endl;
	}
	return 0;
}