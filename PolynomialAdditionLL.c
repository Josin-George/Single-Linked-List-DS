//polynomial addition
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int coeff, exp;
    struct Node *next;
};
/////////////////////////////////
struct Node* make_Node(int c, int e) {
    struct Node* t = (struct Node*)malloc(sizeof(struct Node));
    t->coeff = c; 
    t->exp = e; 
    t->next = NULL;
    return t;
}

//////////////////////////////////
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
/////////////////////////////
struct Node* add_poly(struct Node* p1,struct  Node* p2) {
    struct Node* res = NULL;
    while (p1 && p2) {
        if (p1->exp > p2->exp) 
        { 
            insert(&res, p1->coeff, p1->exp); 
            p1 = p1->next; 
        }
        else if (p1->exp < p2->exp) 
        { 
            insert(&res, p2->coeff, p2->exp); 
            p2 = p2->next; 
        }
        else 
        { 
            insert(&res, p1->coeff + p2->coeff, p1->exp); 
            p1 = p1->next; 
            p2 = p2->next; 
        }
    }
    while (p1) 
    { 
        insert(&res, p1->coeff, p1->exp); 
        p1 = p1->next; 
    }
    while (p2) 
    { 
        insert(&res, p2->coeff, p2->exp); 
        p2 = p2->next; 
    }
    return res;
}

void freePoly(struct Node* h) 
{ 
    while (h) 
    { 
        struct Node* t = h; 
        h = h->next; 
        free(t);
    } 
}
////////////////////////////
int main() {
    struct Node *p1 = NULL, *p2 = NULL;
    int c,e;
    printf("Enter Nodes for Polynomial 1 (coeff exp). Enter '0 -1' to stop:\n");
    while (1) {
        if (scanf("%d %d", &c, &e) != 2) 
        break;
        if (c == 0 && e == -1) 
        break;
        insert(&p1, c, e);
    }
    printf("Enter Nodes for Polynomial 2 (coeff exp). Enter '0 -1' to stop:\n");
    while (1) {
        if (scanf("%d %d", &c, &e) != 2) 
        break;
        if (c == 0 && e == -1) 
        break;
        insert(&p2, c, e);
    }

    printf("\nPolynomial 1: "); 
    display(p1);
    printf("Polynomial 2: "); 
    display(p2);

    struct Node* sum = add_poly(p1, p2);
    printf("\nSum polynomial: "); 
    display(sum);

    freePoly(p1); 
    freePoly(p2); 
    freePoly(sum);
    return 0;
}
