#include "bstree.h"

// ================= LATIHAN 1 =================
address alokasi(infotype x)
{
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x)
{
    if (root == Nil)
    {
        root = alokasi(x);
    }
    else if (x < root->info)
    {
        insertNode(root->left, x);
    }
    else if (x > root->info)
    {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root)
{
    if (root == Nil || root->info == x)
    {
        return root;
    }
    else if (x < root->info)
    {
        return findNode(x, root->left);
    }
    else
    {
        return findNode(x, root->right);
    }
}

void printInorder(address root)
{
    if (root != Nil)
    {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void InOrder(address root)
{
    printInorder(root);
}

// ================= LATIHAN 2 =================
int hitungJumlahNode(address root)
{
    if (root == Nil)
    {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungNode(address root)
{
    return hitungJumlahNode(root);
}

int hitungTotalInfo(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int totalKiri = hitungTotalInfo(root->left, 0);
    int totalKanan = hitungTotalInfo(root->right, 0);
    return start + root->info + totalKiri + totalKanan;
}

int hitungTotal(address root)
{
    return hitungTotalInfo(root, 0);
}

int hitungKedalaman(address root, int start)
{
    if (root == Nil)
    {
        return start;
    }
    int kedalamanKiri = hitungKedalaman(root->left, start + 1);
    int kedalamanKanan = hitungKedalaman(root->right, start + 1);
    if (kedalamanKiri > kedalamanKanan)
    {
        return kedalamanKiri;
    }
    else
    {
        return kedalamanKanan;
    }
}

// ================= LATIHAN 3 =================
void printPreorder(address root)
{
    if (root != Nil)
    {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void preOrder(address root)
{
    printPreorder(root);
}

void printPostorder(address root)
{
    if (root != Nil)
    {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}

void postOrder(address root)
{
    printPostorder(root);
}