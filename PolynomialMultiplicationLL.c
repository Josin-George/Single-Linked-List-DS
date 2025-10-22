  // Polynomial multiplication 
#include <stdio.h>
#include <stdlib.h>
 struct Node {
    int coeff, exp;
    struct Node *next;
};
///////////////////////////
struct Node* make_Node(int c, int e) {
    struct Node* t = (struct Node*)malloc(sizeof(struct Node));
    t->coeff = c; 
    t->exp = e; 
    t->next = NULL;
    return t;
}
///////////////////////////
void insert(struct Node **head, int coeff, int exp) {
    if (coeff == 0) 
        return;
    struct Node *h = *head;
    struct Node *prev = NULL;
    while (h && h->exp > exp) 
        {
             prev = h; 
             h = h->next; 
        }
    if (h && h->exp == exp) 
        {
            h->coeff += coeff;
        if (h->coeff == 0) //after coef addition if it becomes zero
        { 
            if (prev)       ///if not a first node
                prev->next = h->next;
            else                        //it is a first node
                *head = h->next;
            free(h);
        }
        return;
    }
    ///reached where we need to insert the node h->coeff < exp
    struct Node* node = make_Node(coeff, exp);
    if (!prev) //if yes it is the first node
    { 
        node->next = *head; 
        *head = node; 
    }
    else 
    { 
        node->next = prev->next; 
        prev->next = node; 
    }
}
///////////////////////////
void display(struct Node* head) 
{
    if (!head) 
    { 
        printf("0\n"); 
        return; 
    }
    int first = 1;
    while (head) {
        if (!first && head->coeff > 0) 
            printf(" + ");
        if (head->exp == 0) 
            printf("%d", head->coeff);
        else if (head->exp == 1) 
            printf("%d x", head->coeff);
        else 
            printf("%d x^%d", head->coeff, head->exp);
        first = 0;
        head = head->next;
    }
    printf("\n");
}
///////////////////////////
struct Node* multiply(struct Node* p1, struct Node* p2) 
{
    struct Node* res = NULL;
    for (struct Node* a = p1; a; a = a->next) 
    {
        for (struct Node* b = p2; b; b = b->next) {
            insert(&res, a->coeff * b->coeff, a->exp + b->exp);
        }
    }
    return res;
}
///////////////////////////
void freePoly(struct Node* h) 
{ 
    while (h) 
    { 
        struct Node* t = h; 
        h = h->next; 
        free(t);
    } 
}
///////////////////////////
int main() {
    struct Node *p1 = NULL, *p2 = NULL;
    int c,e;
    printf("Enter terms for Polynomial 1 (coeff exp). Enter '0 -1' to stop:\n");
    while (scanf("%d %d", &c, &e) == 2) {
        if (c == 0 && e == -1) 
        break;
        insert(&p1, c, e);
    }
    printf("Enter terms for Polynomial 2 (coeff exp). Enter '0 -1' to stop:\n");
    while (scanf("%d %d", &c, &e) == 2) {
        if (c == 0 && e == -1) 
        break;
        insert(&p2, c, e);
    }

    printf("\nPolynomial 1: "); 
    display(p1);
    printf("Polynomial 2: "); 
    display(p2);

    struct Node* prod = multiply(p1, p2);
    printf("\nProduct polynomial: "); 
    display(prod);

    freePoly(p1); 
    freePoly(p2); 
    freePoly(prod);
    return 0;
}
