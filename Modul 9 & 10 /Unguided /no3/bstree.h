#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

int hitungJumlahNode(address root);
int hitungTotal(address root);
int hitungKedalaman(address root, int start);
void printPreorder(address root);
void printPostorder(address root);

#endif