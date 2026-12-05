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
        	cout << "Book id " << key << " already exists.\n";
    	return root;
	}
	
	void search(Node* root, int key) {
		if(root == NULL) {
			cout << "Book does not exist in the library!" << endl;
			return;
		}
		
		if(key == root->data) {
			cout << "Book exists in the library!" << endl;
			return;
		}
		
		if (key < root->data)
        	search(root->left, key);
    	else
        	search(root->right, key);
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
	root = bst.insert(root, 45);
	root = bst.insert(root, 25);
	root = bst.insert(root, 65);
	root = bst.insert(root, 15);
	root = bst.insert(root, 35);
	root = bst.insert(root, 55);
	root = bst.insert(root, 75);
	
	cout << "Inorder: ";
	bst.inorder(root);
	cout << endl;

	int id;
	cout << "Enter book id to search: ";
	cin >> id;
	bst.search(root, id);

	return 0;
}