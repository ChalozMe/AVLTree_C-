#include "AVLTree.h"
#include <iostream>
using namespace std;


int main() {
    /*
    Node intNode(10);
    Node charNode('B');

    Node charNodeLower('B');

    cout << "Integer Node: " << intNode << endl;
    cout << "Character Node: " << charNode << endl;
    
    if (charNode < charNodeLower) {
        cout << charNode << " is less than " << charNodeLower << endl;
    } else {
        cout << charNode << " is not less than " << charNodeLower << endl;
    }

    if (charNode == charNodeLower) {
        cout << charNode << " is equal to " << charNodeLower << endl;
    }



    //test
    if(10 < 10) cout << "10 < 10" << endl;
    else cout << "10 is not < 10" << endl;
    */

    AVLTree tree;
    tree.insert(Node(10));
    tree.insert(Node(20));
    tree.insert(Node(30));
    tree.insert(Node('A'));
    tree.insert(Node('B'));
    tree.insert(Node('C'));
    tree.insert(Node('a'));

    cout << "Preorder traversal of the constructed AVL tree is \n";
    tree.preOrder();
    cout << '\n';
    
    tree.find(Node(20))->print();
    cout << '\n';
    tree.find(Node('B'))->print();
    cout << '\n';

    tree.find(Node(100)); // Not found

    tree.deleteNode(Node(20));
    cout << "Preorder after deletion of 20 \n";
    tree.preOrder();
    cout << '\n';
    
    return 0;
}
