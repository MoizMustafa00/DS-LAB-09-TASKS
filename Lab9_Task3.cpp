#include<iostream>
using namespace std;

class Node {
public:
	int data;
	Node* left;
	Node* right;
	
	Node(int d)	{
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
        	cout << "Product id " << key << " already exists.\n";
    	return root;
	}
	
	Node* deleteNode(Node* root, int key) {
		if(root == NULL) {
			cout << "Product id " << key << " not found!" << endl;
			return root;
		}
		
		if(key < root->data) {
			root->left = deleteNode(root->left, key);
		}
		else if(key > root->data) {
			root->right = deleteNode(root->right, key);
		}
		else {
			if(root->left == NULL && root->right == NULL) {
				delete root;
				return NULL;
			}
			cout << "Selected product is not a leaf node!" << endl;
		}
		return root;
	}
	
	void inorder(Node* root) {
		if(root == NULL) {
			return;
		}
		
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
	root = bst.insert(root, 80);

	cout << "Before Deletion: ";
	bst.inorder(root);
	cout << endl;
	
	int id;
	cout << "Enter product id to delete: ";
	cin >> id;
	root = bst.deleteNode(root, id);
	
	cout << "After Deletion: ";
	bst.inorder(root);
	cout << endl;
	return 0;
}