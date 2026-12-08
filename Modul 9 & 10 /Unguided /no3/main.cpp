#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World!" << endl;
    
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    
    cout << "In-Order   : ";
    printInorder(root);
    cout << endl;

    cout << "Pre-Order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-Order : ";
    printPostorder(root);
    cout << endl;

    cout << "\n";
    cout << "kedalaman   : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total       : " << hitungTotal(root) << endl;
    
    return 0;
}