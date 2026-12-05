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
		if (root == NULL)
			return new Node(key);

		if (key < root->data)
			root->left = insert(root->left, key);
		else if (key > root->data)
			root->right = insert(root->right, key);
		else
			cout << "Patient id " << key << " already exists.\n";
		return root;
	}

	Node* deleteNode(Node* root, int key) {
		if (root == NULL) {
			cout << "Patient id " << key << " not found." << endl;
			return root;
		}

		if (key < root->data)
			root->left = deleteNode(root->left, key);
		else if (key > root->data)
			root->right = deleteNode(root->right, key);
		else {
			if (root->left != NULL && root->right != NULL) {
				cout << "Selected node does not have exactly one child!" << endl;
			}
			else if (root->left == NULL && root->right == NULL) {
				cout << "Selected node does not have exactly one child!" << endl;
			}
			else {
				Node* child = (root->left != NULL) ? root->left : root->right;
				delete root;
				return child;
			}
		}
		return root;
	}

	void inorder(Node* root) {
		if (root == NULL)
			return;

		inorder(root->left);
		cout << root->data << " ";
		inorder(root->right);
	}
};

int main() {
	BST bst;
	Node* root = NULL;
	root = bst.insert(root, 50);
	root = bst.insert(root, 30);
	root = bst.insert(root, 70);
	root = bst.insert(root, 20);
	root = bst.insert(root, 40);
	root = bst.insert(root, 60);

	cout << "Before Deletion: ";
	bst.inorder(root);
	cout << endl;

	int id;
	cout << "Enter patient id to delete: ";
	cin >> id;
	root = bst.deleteNode(root, id);

	cout << "After Deletion: ";
	bst.inorder(root);
	cout << endl;
	return 0;
}