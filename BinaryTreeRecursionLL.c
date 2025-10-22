#include <stdio.h>
#include <stdlib.h>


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
    if (root == NULL) {
        return create_node(data);
    }
    if (data < root->data)
        root->left = insert(root->left, data);
    else
        root->right = insert(root->right, data);

    return root;
}
//////////////////////////////////////////////////////////
struct Node* build_tree() {
    int data;
    printf("Enter node data (-1 for no node): ");
    scanf("%d", &data);
    if (data == -1) {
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
void inorder(struct Node* root) {
    if (root == NULL)
        return;
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
}

//////////////////////////////////////////////////////////
void preorder(struct Node* root) {
    if (root == NULL)
        return;
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);

}

//////////////////////////////////////////////////////////
void postorder(struct Node* root) {
    if (root == NULL)
        return;
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
}
//////////////////////////////////////////////////////////
int main() {
    printf("Build the tree nodes\n");
    struct Node* root = build_tree();

    printf("\nInorder traversal: ");
    inorder(root);

    printf("\nPreorder traversal: ");
    preorder(root);

    printf("\nPostorder traversal: ");
    postorder(root);

    return 0;
}
