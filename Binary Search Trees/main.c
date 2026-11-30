/*COP 3502C PA5
This program is written by: Alyssa Knez*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSIZE 30

typedef struct Monster {
    char *name;
    char element[MAXSIZE + 1];
    int power;
} Monster;

typedef struct BST_Node {
    Monster *monster;
    struct BST_Node *left;
    struct BST_Node *right;
} BST_Node;

//function prototypes
Monster* createMonster(char *name, char *element, int power);
BST_Node* createNode(Monster *monster);
BST_Node* insert(BST_Node *root, BST_Node *element);
BST_Node* search(BST_Node *root, char *name);
void inorder(BST_Node *root);
BST_Node* parent(BST_Node *root, BST_Node *node);
BST_Node* minVal(BST_Node *root);
BST_Node* delete(BST_Node *root, char *name);
BST_Node* successor(BST_Node *root, char *name);
int rangeCount(BST_Node *root, char *low, char *high);
void freeTree(BST_Node *root);

//helper functions from BST.c
int isLeaf(BST_Node *node) {
    return (node->left == NULL && node->right == NULL);
}

int hasOnlyLeftChild(BST_Node *node) {
    return (node->left != NULL && node->right == NULL);
}

int hasOnlyRightChild(BST_Node *node) {
    return (node->left == NULL && node->right != NULL);
}

Monster* createMonster(char *name, char *element, int power) {
    Monster *newMonster;

    newMonster = malloc(sizeof(Monster));
    newMonster->name = malloc(strlen(name) + 1);

    strcpy(newMonster->name, name);
    strcpy(newMonster->element, element);

    newMonster->power = power;

    return newMonster;
}

BST_Node* createNode(Monster *monster) {
    BST_Node *newNode;

    newNode = malloc(sizeof(BST_Node));

    newNode->monster = monster;

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

BST_Node* insert(BST_Node *root, BST_Node *element) {
    if (root == NULL) {
        //newnode become root
        return element;
    }

    else {
        //insertion to the right
        if (strcmp(element->monster->name, root->monster->name) > 0) {
            if (root->right != NULL) {
                root->right = insert(root->right, element);
            }

            //place node directly to the right of root
            else {
                root->right = element;
            }
        }

        //insertion to the left
        else if (strcmp(element->monster->name, root->monster->name) < 0) {
            if (root->left != NULL) {
                root->left = insert(root->left, element);
            }

            //place node directly to the left of the root
            else {
                root->left = element;
            }
        }

        else if (strcmp(element->monster->name, root->monster->name) == 0) {
            return root;
        }
    }

    return root;
}

BST_Node* search(BST_Node *root, char *name) {
    if (root == NULL) {
        //monster does not exist
        return NULL;
    }

    if (strcmp(name, root->monster->name) == 0) {
        //monster exists
        return root;
    }

    if (strcmp(name, root->monster->name) < 0) {
        return search(root->left, name);
    }

    else {
        return search(root->right, name);
    }
}

void inorder(BST_Node *root) {
    if (root == NULL) {
        return;
    }

    //go left
    inorder(root->left);
    //print the current monster
    printf("%s %s %d\n", root->monster->name, root->monster->element, root->monster->power);
    //go right
    inorder(root->right);
}


BST_Node* parent(BST_Node *root, BST_Node *node) {
    //there is no parent
    if (root == NULL) {
        return NULL;
    }

    //the node is the root, so it has no parent
    if (root == node) {
        return NULL;
    }

    //found the parent
    if (root->left == node || root->right == node) {
        return root;
    }

    //compare the names to decide whether to continue left or right
    if (strcmp(node->monster->name, root->monster->name) < 0) {
        return parent(root->left, node);
    }

    else if (strcmp(node->monster->name, root->monster->name) > 0) {
        return parent(root->right, node);
    }

    else {
        return NULL;
    }
}

//returns pointer to the node storing the minimum value in the tree
BST_Node* minVal(BST_Node *root) {
    if (root->left == NULL) {
        return root;
    }

    else {
        return minVal(root->left);
    }
}

BST_Node* delete(BST_Node *root, char *name) {
    BST_Node *delnode;          //the node we want to delete
    BST_Node *new_del_node;     //the inorder successor
    BST_Node *save_node;        //temporary saving a node
    BST_Node *par;              //the parent of the node being delete

    //find the node to delete
    delnode = search(root, name);

    //find the parent
    par = parent(root, delnode);

    //case 1: leaf node
    if (isLeaf(delnode)) {
        //the node being deleted is the root
        if (par == NULL) {
            free(delnode->monster->name);
            free(delnode->monster);
            free(delnode);
            return NULL;
        }

        //if the node is a left child
        if (strcmp(name, par->monster->name) < 0) {
            free(delnode->monster->name);
            free(delnode->monster);
            free(delnode);
            par->left = NULL;
        }

        //deletes the node if it is a right child
        else {
            free(delnode->monster->name);
            free(delnode->monster);
            free(delnode);
            par->right = NULL;
        }

        return root;
    }

    //case 2: only left child
    if (hasOnlyLeftChild(delnode)) {
        if (par == NULL) {
            save_node = delnode->left;      //save delnode left
            free(delnode->monster->name);
            free(delnode->monster);
            free(delnode);
            return save_node;
        }

        //if delnode is a left child
        if (strcmp(name, par->monster->name) < 0) {
            save_node = par->left;          //save par->left
            par->left = par->left->left;    //set par->left to the deleted nodes left child
            free(save_node->monster->name);
            free(save_node->monster);
            free(save_node);
        }

        else {
            save_node = par->right;         //save par->right
            par->right = par->right->left; //set par->right to the deleted nodes left child
            free(save_node->monster->name);
            free(save_node->monster);
            free(save_node);
        }

        return root;    //return the root of the tree after deletion
    }

    //case 3: only right child
    if (hasOnlyRightChild(delnode)) {
        //handle deleting the root
        if (par == NULL) {
            save_node = delnode->right;
            free(delnode->monster->name);
            free(delnode->monster);
            free(delnode);
            return save_node;
        }

        //handle deleting a left child
        if (strcmp(name, par->monster->name) < 0) {
            save_node = par->left;
            par->left = par->left->right;
            free(save_node->monster->name);
            free(save_node->monster);
            free(save_node);
        }

        //handle deleting a right child
        else {
            save_node = par->right;
            par->right = par->right->right;
            free(save_node->monster->name);
            free(save_node->monster);
            free(save_node);
        }

        return root;
    }

    //case 4: two children
    new_del_node = minVal(delnode->right);

    //save successors data before the recursive delete
    char save_name[MAXSIZE + 1];
    char save_element[MAXSIZE + 1];
    int save_power;

    //copy successors data into saves
    strcpy(save_name, new_del_node->monster->name);
    strcpy(save_element, new_del_node->monster->element);
    save_power = new_del_node->monster->power;

    //recursively delete the new node
    delete(root, save_name);

    //free the monster in delnode
    free(delnode->monster->name);

    //allocates memory and puts address into monster pointer
    delnode->monster->name = malloc(strlen(save_name) + 1);

    //copy save name into new allocation
    strcpy(delnode->monster->name, save_name);

    //copy element into delnode
    strcpy(delnode->monster->element, save_element);

    //set delnode to save power
    delnode->monster->power = save_power;

    return root;
}

BST_Node* successor(BST_Node *root, char *name) {
    BST_Node *successorNode = NULL;

    //BST navigation
    while (root != NULL) {
        //name comes before the current node
        if (strcmp(name, root->monster->name) < 0) {
            successorNode = root;
            root = root->left;
        }

        //name comes after the current node
        else if (strcmp(name, root->monster->name) > 0) {
            root = root->right;
        }

        //they match
        else {
            //move right to search for the smallest node
            root = root->right;
        }
    }

    return successorNode;
}

int rangeCount(BST_Node *root, char *low, char *high) {
    int count = 0;

    if (root == NULL) {
        return 0;
    }
    
    if (strcmp(root->monster->name, low) >= 0 && strcmp(root->monster->name, high) <= 0) {
        //current monster is inside the range
        count++;
    }

    //names in the left subtree are smaller than this node so only search the left if this node is greater than low
    if (strcmp(root->monster->name, low) > 0) {
        count += rangeCount(root->left, low, high);
    }

    //names in the right subtree are smaller than this node so only search the right if this node is less than high
    if (strcmp(root->monster->name, high) < 0) {
        count += rangeCount(root->right, low, high);
    }

    return count;
}

//freeing the subtrees first
void freeTree(BST_Node *root) {
    if (root == NULL) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);

    free(root->monster->name);
    free(root->monster);
    free(root);
}

int main(void) {
    int Q;
    int operation;
    BST_Node *root = NULL;

    Monster *newMonster;
    BST_Node *newNode;

    scanf("%d", &Q);

    //for Q items
    for (int i = 0; i < Q; i++) {
        scanf("%d", &operation);

        switch (operation) {
            case 1: {
                //register
                char name[MAXSIZE + 1];
                char element[MAXSIZE + 1];
                int power;

                scanf("%30s %30s %d", name, element, &power);
                
                if (search(root, name) != NULL) {
                    printf("DUPLICATE\n");
                }

                else {
                    newMonster = createMonster(name, element, power);
                    newNode = createNode(newMonster);
                    root = insert(root, newNode);
                    printf("INSERTED\n");
                }
                break;
            }
            case 2: {
                //remove
                char name[MAXSIZE + 1];

                scanf("%30s", name);

                if (search(root, name) == NULL) {
                    printf("NOT FOUND\n");
                }

                else {
                    root = delete(root, name);
                    printf("DELETED\n");
                }
                break;
            }
            case 3: {
                //find
                char name[MAXSIZE + 1];
                BST_Node *foundNode;

                scanf("%30s", name);

                //storing the search result
                foundNode = search(root, name);

                if (foundNode != NULL) {
                    printf("FOUND %s %d\n", foundNode->monster->element, foundNode->monster->power);
                }

                else {
                    printf("NOT FOUND\n");
                }

                break;
            }
            case 4: {
                //successor
                char name[MAXSIZE + 1];
                BST_Node *successorNode;

                scanf("%30s", name);

                successorNode = successor(root, name);

                if (successorNode == NULL) {
                    printf("NO SUCCESSOR\n");
                }

                else {
                    printf("%s\n", successorNode->monster->name);
                }
                break;
            }
            case 5: {
                //count
                char low[MAXSIZE + 1];
                char high[MAXSIZE + 1];

                scanf("%30s %30s", low, high);

                printf("%d\n", rangeCount(root, low, high));

                break;
            }
            case 6: {
                //display
                if (root == NULL) {
                    printf("EMPTY\n");
                }

                else {
                    inorder(root);
                }
                break;
            }
        }
    }

    freeTree(root);

    return 0;
}