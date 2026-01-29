#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef enum { B, R } NodeColor;

typedef struct Node {
    NodeColor color;
    int data;
    struct Node *Left;
    struct Node *Right;
    struct Node *Parent;
} Node;

Node* create(int num) {
    Node *newNode = malloc(sizeof(Node));
    newNode->data = num;
    newNode->color = R;
    newNode->Left = NULL;
    newNode->Right = NULL;
    newNode->Parent = NULL;
    return newNode;
}

void rotateRight(Node **rootNode, Node *rotateNode) {
    Node *leftNode = rotateNode->Left;
    rotateNode->Left = leftNode->Right;

    if (leftNode->Right != NULL)
        leftNode->Right->Parent = rotateNode;

    leftNode->Parent = rotateNode->Parent;

    if (rotateNode->Parent == NULL)
        *rootNode = leftNode;
    else if (rotateNode == rotateNode->Parent->Right)
        rotateNode->Parent->Right = leftNode;
    else
        rotateNode->Parent->Left = leftNode;

    leftNode->Right = rotateNode;
    rotateNode->Parent = leftNode;
}

void rotateLeft(Node **rootNode, Node *rotateNode) {
    Node *rightNode = rotateNode->Right;
    rotateNode->Right = rightNode->Left;

    if (rightNode->Left != NULL)
        rightNode->Left->Parent = rotateNode;

    rightNode->Parent = rotateNode->Parent;

    if (rotateNode->Parent == NULL)
        *rootNode = rightNode;
    else if (rotateNode == rotateNode->Parent->Right)
        rotateNode->Parent->Right = rightNode;
    else
        rotateNode->Parent->Left = rightNode;

    rightNode->Left = rotateNode;
    rotateNode->Parent = rightNode;
}

void fixInsert(Node **rootNode, Node *newNode){
    while(newNode->Parent != NULL && newNode->Parent->color == R && newNode != *rootNode){
        Node *parentNode = newNode->Parent;
        Node *grandParentNode = parentNode->Parent;

        if(parentNode == grandParentNode->Left){
            Node *uncleNode = grandParentNode->Right;

            if(uncleNode != NULL && uncleNode->color == R){
                grandParentNode->color = R;
                uncleNode->color = B;
                parentNode->color = B;
                newNode = grandParentNode;
            } 
            else{
                if(newNode == parentNode->Right){
                    rotateLeft(rootNode, parentNode);
                    newNode = parentNode;
                    parentNode = newNode->Parent;
                }
                rotateRight(rootNode, grandParentNode);
                NodeColor buferColor = parentNode->color;
                parentNode->color = grandParentNode->color;
                grandParentNode->color = buferColor;
                newNode = parentNode;
            }
        }
        else{
            Node *uncleNode = grandParentNode->Left;

            if(uncleNode != NULL && uncleNode->color == R){
                grandParentNode->color = R;
                uncleNode->color = B;
                parentNode->color = B;
                newNode = grandParentNode;
            } 
            else {
                if(newNode == parentNode->Left){
                    rotateRight(rootNode, parentNode);
                    newNode = parentNode;
                    parentNode = newNode->Parent;
                }
                rotateLeft(rootNode, grandParentNode);
                NodeColor buferColor = parentNode->color;
                parentNode->color = grandParentNode->color;
                grandParentNode->color = buferColor;
                newNode = parentNode;
            }
        }
    }
    (*rootNode)->color = B;
}

void insert(Node **rootNode, int num) {
    if (*rootNode == NULL) {
        *rootNode = create(num);
        (*rootNode)->color = B;
        return;
    }

    Node *presentNode = *rootNode;
    Node *previousNode = NULL;

    while (presentNode != NULL) {
        if (num == presentNode->data) return;
        previousNode = presentNode;
        if (presentNode->data > num)
            presentNode = presentNode->Left;
        else
            presentNode = presentNode->Right;
    }

    Node *newNode = create(num);
    newNode->Parent = previousNode;
    if (previousNode->data > num)
        previousNode->Left = newNode;
    else
        previousNode->Right = newNode;
    fixInsert(rootNode, newNode);
}

void printTree(Node *root, int level) {
    if (root == NULL) return;
    printTree(root->Right, level + 1);
    for (int i = 0; i < level; i++) printf("    ");
    printf("%d(%s)\n", root->data, root->color == R ? "R" : "B");
    printTree(root->Left, level + 1);
}

Node* search(Node *rootNode, int data) {
    Node *currentNode = rootNode;
    while (currentNode != NULL) {
        if (data == currentNode->data) return currentNode;
        else if (data < currentNode->data) currentNode = currentNode->Left;
        else currentNode = currentNode->Right;
    }
    return NULL;
}


Node* findReplace(Node* node) {
    if (node->Left != NULL && node->Right != NULL) {
        node = node->Right;
        while (node->Left != NULL)
            node = node->Left;
        return node;
    }
    if (node->Left == NULL && node->Right == NULL)
        return NULL;
    
    if (node->Left != NULL)
        return node->Left;
    else
        return node->Right;
}

void fixDoubleBlack(Node** rootNode, Node* node) {
    if(node == *rootNode)
        return;

    Node* sibling = (node->Parent->Left == node) ? node->Parent->Right : node->Parent->Left;
    Node* parent = node->Parent;

    if(sibling == NULL) {
        fixDoubleBlack(rootNode, parent);
    } 
    else{
        if (sibling->color == R) {
            parent->color = R;
            sibling->color = B;
            if (sibling == parent->Left)
                rotateRight(rootNode, parent);
            else
                rotateLeft(rootNode, parent);
            fixDoubleBlack(rootNode, node);
        } 
        else{
            int hasRedChild = (sibling->Left != NULL && sibling->Left->color == R) ||
                            (sibling->Right != NULL && sibling->Right->color == R);
            
            if(hasRedChild){
                if(sibling->Left != NULL && sibling->Left->color == R){
                    if(sibling == parent->Left) {
                        sibling->Left->color = sibling->color;
                        sibling->color = parent->color;
                        rotateRight(rootNode, parent);
                    }
                    else{
                        sibling->Left->color = parent->color;
                        rotateRight(rootNode, sibling);
                        rotateLeft(rootNode, parent);
                    }
                } 
                else{
                    if(sibling == parent->Left){
                        sibling->Right->color = parent->color;
                        rotateLeft(rootNode, sibling);
                        rotateRight(rootNode, parent);
                    } 
                    else{
                        sibling->Right->color = sibling->color;
                        sibling->color = parent->color;
                        rotateLeft(rootNode, parent);
                    }
                }
                parent->color = B;
            } 
            else{
                sibling->color = R;
                if(parent->color == B)
                    fixDoubleBlack(rootNode, parent);
                else
                    parent->color = B;
            }
        }
    }
}

void deleteNode(Node** rootNode, Node* node) {
    Node* BSTNode = findReplace(node);
    int idDoubleBlack = ((BSTNode == NULL || BSTNode->color == B) && (node->color == B));
    Node* parent = node->Parent;

    if (BSTNode == NULL) {
        if (node == *rootNode) {
            *rootNode = NULL;
        }
        else {
            if (idDoubleBlack) {
                fixDoubleBlack(rootNode, node);
            }
            else {
                Node* sibling = (node->Parent->Left == node) ? node->Parent->Right : node->Parent->Left;
                if (sibling != NULL)
                    sibling->color = R;
            }
            
            if (node == parent->Left)
                parent->Left = NULL;
            else
                parent->Right = NULL;
        }
        free(node);
        return;
    }

    if (node->Left == NULL || node->Right == NULL) {
        if (node == *rootNode) {
            node->data = BSTNode->data;
            node->Left = node->Right = NULL;
            free(BSTNode);
        }
        else {
            if(node == parent->Left)
                parent->Left = BSTNode;
            else
                parent->Right = BSTNode;

            free(node);
            BSTNode->Parent = parent;
            if(idDoubleBlack)
                fixDoubleBlack(rootNode, BSTNode);
            else
                BSTNode->color = B;
        }
        return;
    }

    int temp = BSTNode->data;
    BSTNode->data = node->data;
    node->data = temp;
    deleteNode(rootNode, BSTNode);
}

void delete(Node** rootNode, int num) {
    if (*rootNode == NULL)
        return;
    Node* node = search(*rootNode, num);
    if (node == NULL || node->data != num) {
        printf("Not found\n");
        return;
    }
    deleteNode(rootNode, node);
}

