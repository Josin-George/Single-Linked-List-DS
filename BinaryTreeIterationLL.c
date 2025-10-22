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
//L,root,R
//////////////rootNull and empty?,rootNull?,rootpush,Leftpush until null,pop,print,right

void inorder(struct Node* root) {
    top = -1; 
    struct Node* ptr = root;

    while (ptr != NULL || !isEmpty()) 
    {
        while (ptr != NULL) 
        {
            push(ptr);
            ptr = ptr->left;
        }

        ptr = pop();
        printf("%d ", ptr->data);

        ptr = ptr->right;
    }
}
//////////////////////////////////////////////////////////
//root,L,R
////////////////////////empty? pop,print,rightpush,leftpush,repeat
void preorder(struct Node* root) {
 //   if (!root) 
 //   return;

    top = -1; 
    push(root);

    while (!isEmpty()) 
    {
        struct Node* node = pop();
        printf("%d ", node->data);

        if (node->right) 
            push(node->right);
        if (node->left) 
            push(node->left);
    }
}

//////////////////////////////////////////////////////////
//L,R,root
//leftmostprint,rightcheck?,pop,right,
void postorder(struct Node* root) {
    struct Node* ptr = root;
    struct Node* temp = NULL; 
    top = -1; 

    while (1) 
    {
        while (ptr->left != NULL) 
        {
            push(ptr);
            ptr = ptr->left;
        }
        while (ptr->right == NULL || ptr->right == temp) 
        {
            printf("%d ", ptr->data);
            temp = ptr;
            if (isEmpty())
                return;
            ptr = pop(); 
        }
        push(ptr);
        ptr = ptr->right;
    }
    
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
