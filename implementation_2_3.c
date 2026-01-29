#include <stdio.h>
#include <stdlib.h>

typedef struct NodeRB {
    int key[3];
    struct NodeRB *children[4];
    struct NodeRB *parent;
    int keyNumber; 
} NodeRB;

NodeRB* createNode(int data) {
    NodeRB *newNode = (NodeRB*)malloc(sizeof(NodeRB));
    newNode->key[0] = data;
    newNode->keyNumber = 1;
    newNode->children[0] = newNode->children[1] = newNode->children[2] = newNode->children[3] = NULL;
    newNode->parent = NULL;
    return newNode;
}


void fixInsert(NodeRB **root, NodeRB *node, int data){
    int one = node->key[0], mid = node->key[1], three = data;

    if (one > mid){int temp = one; one = mid; mid = temp;}
    if (one > three){int temp = one; one = three; three = temp;}
    if (mid > three){int temp = mid; mid = three; three = temp;}

    NodeRB* childrenOne = createNode(one);
    NodeRB* childrenTwo = createNode(three);
    NodeRB* parentNode = node->parent;
    

    if(node->children[0] && node->children[1] && node->children[2] && node->children[3]){
        childrenOne->children[0] = node->children[0];
        childrenOne->children[1] = node->children[1];
        childrenOne->children[0]->parent = childrenOne;
        childrenOne->children[1]->parent = childrenOne;

        childrenTwo->children[0] = node->children[2];
        childrenTwo->children[1] = node->children[3];
        childrenTwo->children[0]->parent = childrenTwo;
        childrenTwo->children[1]->parent = childrenTwo;
    }

    if(parentNode == NULL){
        NodeRB *newNode = createNode(mid);
        newNode->children[0] = childrenOne;
        newNode->children[1] = childrenTwo;
        childrenOne->parent = newNode;
        childrenTwo->parent = newNode;
        *root = newNode;
        free(node);
    }
    else{
        childrenOne->parent = parentNode;
        childrenTwo->parent = parentNode;
        if(parentNode->keyNumber == 1){
            if(parentNode->key[0] < mid){
                parentNode->key[1] = mid;
                parentNode->children[2] = childrenTwo;
                parentNode->children[1] = childrenOne;
            }
            else{
                parentNode->key[1] = parentNode->key[0];
                parentNode->key[0] = mid;
                parentNode->children[2] = parentNode->children[1];
                parentNode->children[0] = childrenOne;
                parentNode->children[1] = childrenTwo;
            }
            parentNode->keyNumber = 2;
            free(node);
        }
        else{
            if(node == parentNode->children[2]){
                parentNode->key[2] = mid;
                parentNode->children[2] = childrenOne;
                parentNode->children[3] = childrenTwo;
            }
            else if(node == parentNode->children[1]){
                parentNode->key[2] = parentNode->key[1];
                parentNode->key[1] = mid;
                parentNode->children[3] = parentNode->children[2];
                parentNode->children[1] = childrenOne;
                parentNode->children[2] = childrenTwo;
            }
            else{
                parentNode->key[2] = parentNode->key[1];
                parentNode->key[1] = parentNode->key[0];
                parentNode->key[0] = mid;
                parentNode->children[3] = parentNode->children[2];
                parentNode->children[2] = parentNode->children[1];
                parentNode->children[0] = childrenOne;
                parentNode->children[1] = childrenTwo;
            }
            free(node);
            fixInsert(root, parentNode, mid);
        }
    }
}


void insertRB(NodeRB **root, int data){
    if(*root == NULL){
        *root = createNode(data);
    }

    else{
        NodeRB* currentNode = *root;
        NodeRB* previousNode = NULL;
        while(currentNode->children[0] || currentNode->children[1] || currentNode->children[2]){
            previousNode = currentNode;
            if(currentNode->keyNumber == 1){
                if(data > currentNode->key[0])
                    currentNode = currentNode->children[1];
                else
                    currentNode = currentNode->children[0];
            }
            else{
                if(data > currentNode->key[1])
                    currentNode = currentNode->children[2];
                else if(data < currentNode->key[0])
                    currentNode = currentNode->children[0];
                else
                    currentNode = currentNode->children[1];
            }
        }

        if(currentNode->keyNumber == 1){
            if(currentNode->key[0] < data)
                currentNode->key[1] = data;
            else{
                currentNode->key[1] = currentNode->key[0];
                currentNode->key[0] = data;
            }
            currentNode->keyNumber = 2;
        }
        else{
            fixInsert(root ,currentNode, data);
        }
    }
}

NodeRB* searchRB(NodeRB *root, int data) {
    NodeRB *currentNode = root;
    while (currentNode) {
        if (currentNode->key[0] == data || (currentNode->keyNumber == 2 && currentNode->key[1] == data)) {
            return currentNode;
        } else if (currentNode->keyNumber == 1) {
            if (data > currentNode->key[0]) currentNode = currentNode->children[1];
            else currentNode = currentNode->children[0];
        } else if (currentNode->keyNumber == 2) {
            if (data > currentNode->key[1]) currentNode = currentNode->children[2];
            else if (data < currentNode->key[0]) currentNode = currentNode->children[0];
            else currentNode = currentNode->children[1];
        } else {
            return NULL;
        }
    }
    printf("Not found!\n");
    return NULL;
}

NodeRB* findReplacement(NodeRB *node, int data){
    if(node->keyNumber == 1){
        node = node->children[0];
    }
    else if(node->keyNumber == 2){
        if(node->key[0] == data){
            node = node->children[0];
        }
        else if(node->key[1] == data){
            node = node->children[1];
        }
    }
    
    while(node->children[0]){
        if(node->keyNumber == 1){
            node = node->children[1];
        }
        else if(node->keyNumber == 2){
            node = node->children[2];
        }
    }
    return node;
}

void deleteLeaf(NodeRB **root, NodeRB *deleteNode , int data){
    if(deleteNode->keyNumber == 2){
        if(data == deleteNode->key[0]){
            deleteNode->key[0] = deleteNode->key[1];
        }
        deleteNode->keyNumber = 1;
    }
    else{
        while(1){
            NodeRB* parentNode = deleteNode->parent;
                
            if (parentNode->keyNumber == 1 && (parentNode->children[0]->keyNumber == 2 || parentNode->children[1]->keyNumber == 2)) {
                if (deleteNode == parentNode->children[0] && parentNode->children[1]->keyNumber == 2) {
                    deleteNode->key[0] = parentNode->key[0];
                    parentNode->key[0] = parentNode->children[1]->key[0];
                    parentNode->children[1]->key[0] = parentNode->children[1]->key[1];
                    if(deleteNode->children[0]){
                        deleteNode->children[1] = parentNode->children[1]->children[0];
                        parentNode->children[1]->children[0] = parentNode->children[1]->children[1]; 
                        parentNode->children[1]->children[1] = parentNode->children[1]->children[2]; 
                        deleteNode->children[1]->parent = deleteNode;
                    }
                    parentNode->children[1]->keyNumber = 1;
                } 
                else if (deleteNode == parentNode->children[1] && parentNode->children[0]->keyNumber == 2) {
                    deleteNode->key[0] = parentNode->key[0];
                    parentNode->key[0] = parentNode->children[0]->key[1];
                    if(deleteNode->children[0]){
                        deleteNode->children[1] = deleteNode->children[0];
                        deleteNode->children[0] = parentNode->children[0]->children[2];
                        deleteNode->children[0]->parent = deleteNode;
                    }
                    parentNode->children[0]->keyNumber = 1;
                }
                break;
            }
            else if(parentNode->keyNumber == 2){
                if(parentNode->children[0]->keyNumber == 2 || parentNode->children[1]->keyNumber == 2 || parentNode->children[2]->keyNumber == 2){
                    if(parentNode->children[0] == deleteNode){
                        if(parentNode->children[1]->keyNumber == 2){
                                deleteNode->key[0] = parentNode->key[0];
                                parentNode->key[0] = parentNode->children[1]->key[0];
                                parentNode->children[1]->key[0] = parentNode->children[1]->key[1];
                                if(deleteNode->children[0]){
                                    deleteNode->children[1] = parentNode->children[1]->children[0];
                                    parentNode->children[1]->children[0] = parentNode->children[1]->children[1];
                                    parentNode->children[1]->children[1] = parentNode->children[1]->children[2];
                                    deleteNode->children[1]->parent = deleteNode;

                                }
                                parentNode->children[1]->keyNumber = 1;
                        }
                        else if(parentNode->children[2]->keyNumber == 2){
                                parentNode->children[0]->keyNumber = 2;
                                parentNode->children[0]->key[0] = parentNode->key[0];
                                parentNode->children[0]->key[1] = parentNode->children[1]->key[0];
                                if(deleteNode->children[0]){
                                    deleteNode->children[1] = parentNode->children[1]->children[0];
                                    deleteNode->children[2] = parentNode->children[1]->children[1];
                                    deleteNode->children[1]->parent = deleteNode;
                                    deleteNode->children[2]->parent = deleteNode;
                                }
                                parentNode->children[1] = parentNode->children[2];
                                parentNode->key[0] = parentNode->key[1];
                                free(parentNode->children[2]);
                                parentNode->children[2] = NULL;
                                parentNode->keyNumber = 1;
                        }
                        }
                        else if(parentNode->children[1] == deleteNode){
                            if(parentNode->children[0]->keyNumber == 2){
                                deleteNode->key[0] = parentNode->key[0];
                                parentNode->key[0] = parentNode->children[0]->key[1];
                                if(deleteNode->children[0]){
                                    deleteNode->children[1] = deleteNode->children[0];
                                    deleteNode->children[0] = parentNode->children[0]->children[2]; 
                                    deleteNode->children[0]->parent = deleteNode;
                                }
                                parentNode->children[0]->keyNumber = 1;
                        }
                        else if(parentNode->children[2]->keyNumber == 2){
                                deleteNode->key[0] = parentNode->key[1];
                                parentNode->key[1] = parentNode->children[2]->key[0];
                                parentNode->children[2]->key[0] = parentNode->children[2]->key[1];
                                if(deleteNode->children[0]){
                                    deleteNode->children[1] = parentNode->children[2]->children[0];
                                    parentNode->children[2]->children[0] = parentNode->children[2]->children[1];
                                    parentNode->children[2]->children[1] = parentNode->children[2]->children[2];
                                    deleteNode->children[1]->parent = deleteNode;
                                }
                                parentNode->children[2]->keyNumber = 1;
                        }
                        }
                        else if(parentNode->children[2] == deleteNode){
                            if(parentNode->children[1]->keyNumber == 2){
                                deleteNode->key[0] = parentNode->key[1];
                                parentNode->key[1] = parentNode->children[1]->key[1];
                                if(deleteNode->children[0]){
                                    deleteNode->children[1] = deleteNode->children[0];
                                    deleteNode->children[0] = parentNode->children[1]->children[2];
                                    deleteNode->children[0]->parent = deleteNode;
                                }
                                parentNode->children[1]->keyNumber = 1;
                            }
                            else if(parentNode->children[0]->keyNumber == 2){
                                parentNode->children[1]->keyNumber = 2;
                                parentNode->children[1]->key[1] = parentNode->key[1];
                                parentNode->keyNumber = 1;
                                if(deleteNode->children[0]){
                                    parentNode->children[1]->children[2] = deleteNode->children[0]; 
                                    parentNode->children[1]->children[2]->parent = parentNode->children[1];
                                }
                                free(deleteNode);
                                parentNode->children[2] = NULL;
                            }
                        }
                    break;
                }
            }
            
            if(parentNode->keyNumber == 1){
                if(parentNode->children[1] == deleteNode){
                    parentNode->children[0]->keyNumber = 2;
                    parentNode->children[0]->key[1] = parentNode->key[0];
                    if(deleteNode->children[0]){
                        parentNode->children[0]->children[2] = deleteNode->children[0];
                        parentNode->children[0]->children[2]->parent = parentNode->children[0];
                    }
                }
                else if(parentNode->children[0] == deleteNode){
                    parentNode->children[0]->keyNumber = 2;
                    parentNode->children[0]->key[0] = parentNode->key[0];
                    parentNode->children[0]->key[1] = parentNode->children[1]->key[0];
                    if(deleteNode->children[0]){
                        parentNode->children[0]->children[1] =  parentNode->children[1]->children[0];
                        parentNode->children[0]->children[2] =  parentNode->children[1]->children[1];
                        parentNode->children[0]->children[1]->parent = parentNode->children[0];
                        parentNode->children[0]->children[2]->parent = parentNode->children[0];
                    }
                }
                free(parentNode->children[1]);
                parentNode->children[1] = NULL;
            }
            else if(parentNode->keyNumber == 2){
                if(deleteNode == parentNode->children[0]){
                    parentNode->children[0]->keyNumber = 2;
                    parentNode->children[0]->key[0] = parentNode->key[0];
                    parentNode->children[0]->key[1] = parentNode->children[1]->key[0];
                    parentNode->key[0] = parentNode->key[1];
                    if(deleteNode->children[0]){
                        parentNode->children[0]->children[1] = parentNode->children[1]->children[0];
                        parentNode->children[0]->children[2] = parentNode->children[1]->children[1];
                        parentNode->children[0]->children[1]->parent = parentNode->children[0];
                        parentNode->children[0]->children[2]->parent = parentNode->children[0];
                    }
                    parentNode->children[1] = parentNode->children[2];
                }
                else if(deleteNode == parentNode->children[1]){
                    parentNode->children[0]->keyNumber = 2;
                    parentNode->children[0]->key[1] = parentNode->key[0];
                    parentNode->key[0] = parentNode->key[1];
                    if(deleteNode->children[0]){
                        parentNode->children[0]->children[2] = deleteNode->children[0];
                        parentNode->children[0]->children[2]->parent = parentNode->children[0];
                    }
                    parentNode->children[1] = parentNode->children[2];
                }
                else if(deleteNode == parentNode->children[2]){
                    parentNode->children[1]->keyNumber = 2;
                    parentNode->children[1]->key[1] = parentNode->key[1];
                    if(deleteNode->children[0]){
                        parentNode->children[1]->children[2] = deleteNode->children[0];
                        parentNode->children[1]->children[2]->parent = parentNode->children[1];
                    }
                }
                free(parentNode->children[2]);
                parentNode->children[2] = NULL;
                parentNode->keyNumber = 1;
                break;
            }
            deleteNode = parentNode;
            
            if(parentNode == *root){
                *root = parentNode->children[0];
                (*root)->parent = NULL; 
                free(parentNode);
                break;
            }
        }
    }
}

void deleteRB(NodeRB **root, int data){
    NodeRB *deleteNode = searchRB(*root, data);
    if(!deleteNode){
        return;
    }
    if(!deleteNode->children[0]){
        if(deleteNode == *root && deleteNode->keyNumber == 1){
            *root = NULL;
        }
        else{
            deleteLeaf(root, deleteNode, data);
        }
    }
    else{
        NodeRB* replacementNode = findReplacement(deleteNode, data);
        int num;
        if(data == deleteNode->key[0])
            deleteNode->key[0] = replacementNode->key[replacementNode->keyNumber - 1];
        else if(data == deleteNode->key[1])
            deleteNode->key[1] = replacementNode->key[replacementNode->keyNumber - 1];

        deleteLeaf(root, replacementNode, replacementNode->key[replacementNode->keyNumber - 1]);
    }
}


void printTreeWB(NodeRB *node, int level) {
    if (node == NULL) {
        return;
    }
    for (int i = 0; i < level; i++) {
        printf("  "); 
    }
    printf("[");
    for (int j = 0; j < node->keyNumber; j++) {
        printf("%d", node->key[j]);
        if (j < node->keyNumber - 1) printf(", ");
    }
    printf("]\n");
    for (int i = 0; i <= node->keyNumber; i++) {
        if (node->children[i]) {
            printTreeWB(node->children[i], level + 1);
        }
    }
}

int main(void){
    NodeRB *root = NULL;
    for(int i = 10; i<=310; i += 10)
        insertRB(&root, i);
    deleteRB(&root, 160);
    deleteRB(&root, 240);
    deleteRB(&root, 80);
    deleteRB(&root, 230);
    deleteRB(&root, 220);
    deleteRB(&root, 150);
    deleteRB(&root, 140);
    deleteRB(&root, 210);
    deleteRB(&root, 200);
    deleteRB(&root, 190);
    deleteRB(&root, 180);
    deleteRB(&root, 170);
    deleteRB(&root, 280);
    deleteRB(&root, 130);
    deleteRB(&root, 120);
    deleteRB(&root, 110);
    deleteRB(&root, 300);
    deleteRB(&root, 100);
    deleteRB(&root, 90);
    printTreeWB(root, 0);

    return 0;
}