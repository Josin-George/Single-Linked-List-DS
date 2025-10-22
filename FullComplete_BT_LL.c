#include <stdio.h>
#include <stdlib.h>

#define MAX 100
struct Node* stack[MAX];
int top = -1;
//////////////////////////////////////////////////////////
//Stack Operations

void push(struct Node* node) {
    if (top == MAX - 1) //overflow
    return; 
    stack[++top] = node;
}
///////////////////////////
struct Node* pop() {
    if (top == -1) //underflow
        return NULL; 
    return stack[top--];
}
///////////////////////////
int isEmpty() {
    return top == -1;
}
///////////////////////////



//////////////////////////////////////////////////////////
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

//////////////////////////////////////////////////////////
struct Node* create_node(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

//////////////////////////////////////////////////////////
struct Node* insert(struct Node* root, int data) {
    if (root == NULL) 
    {
        return create_node(data);
    }
    if (data < root->data)
        root->left = insert(root->left, data);
    else
        root->right = insert(root->right, data);

    return root;
}
//////////////////////////////////////////////////////////
struct Node* build_tree() 
{
    int data;
    printf("Enter node data (-1 for no node): ");
    scanf("%d", &data);
    if (data == -1) 
    {
        return NULL; 
    }
    struct Node* node = create_node(data);
    printf("Enter left child of %d:\n", data);
    node->left = build_tree(); 
    printf("Enter right child of %d:\n", data);
    node->right = build_tree(); 
    return node;
}
//////////////////////////////////////////////////////////
int isFullBinaryTree(struct Node* root) 
{
    if (root == NULL)
        return 1;

    if (root->left == NULL && root->right == NULL)
        return 1;

    if (root->left && root->right)
        return isFullBinaryTree(root->left) && isFullBinaryTree(root->right);

    return 0;
}
//////////////////////////////////////////////////////////
int countNodes(struct Node* root) 
{
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}
//////////////////////////////////////////////////////////
int isCompleteBinaryTree(struct Node* root, int index, int totalNodes) 
{
    if (root == NULL)
        return 1;

    if (index >= totalNodes)
        return 0;

    return (
        isCompleteBinaryTree(root->left, 2 * index + 1, totalNodes) && isCompleteBinaryTree(root->right, 2 * index + 2, totalNodes)
    );
}

//////////////////////////////////////////////////////////


int main() {
    printf("Build the binary tree:\n");
    struct Node* root = build_tree();

    int totalNodes = countNodes(root);

    if (isFullBinaryTree(root))
        printf("\n The tree is a FULL binary tree.\n");
    else
        printf("\n The tree is NOT a full binary tree.\n");

    if (isCompleteBinaryTree(root, 0, totalNodes))
        printf(" The tree is a COMPLETE binary tree.\n");
    else
        printf(" The tree is NOT a complete binary tree.\n");

    return 0;
}