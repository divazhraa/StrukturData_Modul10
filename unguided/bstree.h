#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node
{
    infotype info;
    address left;
    address right;
};

// Prototipe Latihan 1
address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void InOrder(address root);

// Prototipe Latihan 2
int hitungJumlahNode(address root);
int hitungNode(address root);
int hitungTotalInfo(address root, int start);
int hitungTotal(address root);
int hitungKedalaman(address root, int start);

// Prototipe Latihan 3
void printPreorder(address root);
void preOrder(address root);
void printPostorder(address root);
void postOrder(address root);

#endif