/* 

	Written by faculty of St. Olaf College, Barbara Z Johnson and <Your Name Here>

*/

#include <iostream>
#include <queue>
#include "btnode.hpp"

using namespace std;

// Creating a Binary Tree
class BinaryTree {
	private:
    	BTNode* root;

	public:
    	BinaryTree() { // Constructor
        	root = NULL;
    	}

    	void insert(int val) { // Insert elements into the binary tree
        	if(root==NULL){ // special case: insert into empty tree
				root = new BTNode(val);
				return;
			}

			queue<BTNode*> temp;
			temp.push(root);

			while(!temp.empty()){
				BTNode* current = temp.front();
				temp.pop();

				if(current->getLeftChild()!=NULL){
					temp.push(current->getLeftChild());
				} else{
					current->setLeftChild(new BTNode(val));
					return;
				}

				if(current->getRightChild()!=NULL){
					temp.push(current->getRightChild());
				} else{
					current->setRightChild(new BTNode(val));
					return;
				}
			}
	    } 
	    
	// traverse from root to parent of last so that we can recycle the child Node's memory
    void deleteLastNode(BTNode * last) {
		BTNode * current;
		if(root->getLeftChild()==NULL && root->getRightChild()==NULL){ //single node tree
			current=root;
			root=nullptr;
			delete current;
			return;
		} 
		
		queue<BTNode*> temp;
		temp.push(root);

    	while(!temp.empty()){
			current = temp.front();
			temp.pop();
			if(current->getRightChild()){
				if(current->getRightChild()==last){
					current->setRightChild(NULL);
					delete last;
					return;
				} else{
					temp.push(current->getRightChild());
				}
			}
			if(current->getLeftChild()){
				if(current->getLeftChild()==last){
					current->setLeftChild(NULL);
					delete last;
					return;
				} else{
					temp.push(current->getLeftChild());
				}
			}
		}
    }  


	bool remove(int val) {
		if (root==NULL){ // special case: empty tree ... return false and print message about trying to remove from empty tree
			return false;
		}
	
		if (root->getLeftChild()==NULL && root->getRightChild()==NULL){// special case: single node
			if (root->getVal()==val){
				delete root;
				return true;
			} else{
				return false;
			}
		}
	
		queue<BTNode*> temp;
		temp.push(root);

		BTNode* current;
		BTNode* valNode=NULL;

		while(!temp.empty()){
			current=temp.front();
			temp.pop();

			if(current->getVal()==val){
				valNode = current;
			}
			if(current->getLeftChild()){
				temp.push(current->getLeftChild());
			}
			if(current->getRightChild()){
				temp.push(current->getRightChild());
			}
		}

		if(valNode){
			int tempval = current->getVal();
			valNode->setVal(tempval);
			deleteLastNode(current);
			return true;
		}
  		return false;  
	}

	//getter to get rootnode
	BTNode* getroot() {
 	   return root;
 	   }

	// Print elements in the binary tree as a tree structure
	void printTree(BTNode* node, int indent = 0) {
    	if (node == NULL) {
            return;
    	}
    	printTree(node->getRightChild(), indent + 4);
    	for (int i = 0; i < indent; i++) {
            cout << " ";
    	}
    	cout << node->getVal() << endl;
    	printTree(node->getLeftChild(), indent + 4);
    }

    void printTree() {
        printTree(root);
	}

	void preorder(BTNode *node){
		if(node){
			cout << node->getVal() << " ";
			preorder(node->getLeftChild());
			preorder(node->getRightChild());
		}
	}
	void preorder(){
		preorder(root);
		cout << endl;
	}
	
	void inorder(BTNode *node){
		if(node){
			inorder(node->getLeftChild());
			cout << node->getVal() << " ";
			inorder(node->getRightChild());
		}
	}
	void inorder(){
		inorder(root);
		cout << endl;
	}
	
	void postorder(BTNode *node){
		if(node){
			postorder(node->getLeftChild());
			postorder(node->getRightChild());
			cout << node->getVal() << " ";
		}
	}
	void postorder(){
		postorder(root);
		cout << endl;
	}
		
}; 

int main() {
   BinaryTree tree;
    
    tree.insert(4); 
    tree.insert(2);
    tree.insert(6);
    tree.insert(1);
    tree.insert(3);
    tree.insert(5);
    tree.insert(7);

    cout << "Binary Tree:" << endl;
    tree.printTree();

	cout << "Binary Tree (preorder):" << endl;
	tree.preorder();

	cout << "Binary Tree (inorder):" << endl;
	tree.inorder();

	cout << "Binary Tree (postorder):" << endl;
	tree.postorder();

    return 0;
}

