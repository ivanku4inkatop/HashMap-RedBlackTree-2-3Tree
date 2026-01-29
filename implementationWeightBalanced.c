#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node* left;
    struct Node* right;
    int weight; 
}Node;

Node* createNode(int key) {
    Node* node = malloc(sizeof(Node));
    node->key = key;
    node->left = node->right = NULL;
    node->weight = 1; 
    return node;
}

int updateWeight(Node* node) {
    if (node == NULL) 
        return 0;
    node->weight = 1 + updateWeight(node->left) + updateWeight(node->right);
    return 
        node->weight;
}

Node* rotateLeft(Node* node) {
    Node* newRoot = node->right;
    node->right = newRoot->left;
    newRoot->left = node;
    updateWeight(node);
    updateWeight(newRoot);
    return newRoot;
}

Node* rotateRight(Node* node) {
    Node* newRoot = node->left;
    node->left = newRoot->right;
    newRoot->right = node;
    updateWeight(node);
    updateWeight(newRoot);
    return newRoot;
}

Node* balance(Node* node) {
    if (node == NULL) return NULL;
    updateWeight(node);
    
    int balanceFactor;
    if(node->left){
        balanceFactor = node->left->weight;
    } 
    else{
        balanceFactor = 0;
    }
    if(node->right){
        balanceFactor -= node->right->weight;
    }
    else{
        balanceFactor -= 0;
    }

    if(balanceFactor > 1){
        int leftBalanceFactor = (node->left->left ? node->left->left->weight : 0) - (node->left->right ? node->left->right->weight : 0);
        if (leftBalanceFactor < 0) {
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);
    }
    if(balanceFactor < -1){
        int rightBalanceFactor = (node->right->left ? node->right->left->weight : 0) - (node->right->right ? node->right->right->weight : 0);
        if (rightBalanceFactor > 0) {
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node); 
    }
    
    return node;
}

void insert(Node** root, int key) {
    if(*root == NULL){
        *root = createNode(key);
        return;
    }

    if(key < (*root)->key){
        insert(&(*root)->left, key);
    }
    else{
        insert(&(*root)->right, key);
    }

    *root = balance(*root);
}

Node* search(Node* root, int key) {
    while (root != NULL) {
        if (root->key == key) {
            return root;
        }
        root = (key < root->key) ? root->left : root->right;
    }
    return NULL;
}


Node* findMin(Node* node) {
    while (node && node->left) {
        node = node->left;
    }
    return node;
}

void delete(Node** root, int key) {
    if(*root == NULL) 
        return;

    if(key < (*root)->key) {
        delete(&(*root)->left, key);
    }
    else if(key > (*root)->key) {
        delete(&(*root)->right, key);
    }
    else{
        if((*root)->left == NULL) {
            Node* temp = (*root)->right;
            free(*root);
            *root = temp;
        }
        else if((*root)->right == NULL) {
            Node* temp = (*root)->left;
            free(*root);
            *root = temp;
        }
        else{
            Node* temp = findMin((*root)->right);
            (*root)->key = temp->key;
            delete(&(*root)->right, temp->key);
        }
    }

    if (*root != NULL) {
        *root = balance(*root);
    }
}

void printTree(Node *root, int level) {
    if (root == NULL) return;
    printTree(root->right, level + 1);
    for (int i = 0; i < level; i++) printf("    ");
    printf("%d (%d)\n", root->key, root->weight);
    printTree(root->left, level + 1);
}

