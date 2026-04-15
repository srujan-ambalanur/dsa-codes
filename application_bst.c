#include <stdio.h>
#include <stdlib.h>

struct tree {
    int data;
    struct tree *left;
    struct tree *right;
};

typedef struct tree TREE;
TREE* insert_into_bst(TREE*, int);
void inorder(TREE*);
void preorder(TREE*);
void postorder(TREE*);
TREE* delete_from_bst(TREE*, int);


TREE* insert_into_bst(TREE* root, int data) {
    TREE *newnode, *currnode, *parent;

    newnode = (TREE*)malloc(sizeof(TREE));
    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        return root;
    }

    newnode->data = data;
    newnode->left = NULL;
    newnode->right = NULL;

    if (root == NULL) {
        printf("First patient admitted\n");
        return newnode;
    }

    currnode = root;
    parent = NULL;

    while (currnode != NULL) {
        parent = currnode;
        if (data < currnode->data)
            currnode = currnode->left;
        else
            currnode = currnode->right;
    }

    if (data < parent->data)
        parent->left = newnode;
    else
        parent->right = newnode;

    printf("Patient admitted successfully\n");
    return root;
}


void inorder(TREE* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}


void preorder(TREE* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}


void postorder(TREE* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}


TREE* delete_from_bst(TREE* root, int data) {
    TREE *currnode = root, *parent = NULL, *successor, *p;

    if (root == NULL) {
        printf("No patients in hospital\n");
        return root;
    }


    while (currnode != NULL && currnode->data != data) {
        parent = currnode;
        if (data < currnode->data)
            currnode = currnode->left;
        else
            currnode = currnode->right;
    }

    if (currnode == NULL) {
        printf("Patient not found\n");
        return root;
    }


    if (currnode->left == NULL)
        p = currnode->right;
    else if (currnode->right == NULL)
        p = currnode->left;
    else {

        successor = currnode->right;
        while (successor->left != NULL)
            successor = successor->left;

        successor->left = currnode->left;
        p = currnode->right;
    }

    if (parent == NULL) {
        free(currnode);
        printf("Patient discharged\n");
        return p;
    }

    if (currnode == parent->left)
        parent->left = p;
    else
        parent->right = p;

    free(currnode);
    printf("Patient discharged\n");
    return root;
}


int main() {
    TREE *root = NULL;
    int choice, data;

    while (1) {
        printf("\n***** Hospital Patient Menu *****\n");
        printf("1. Admit Patient\n");
        printf("2. Display Patients (Inorder)\n");
        printf("3. Preorder Display\n");
        printf("4. Postorder Display\n");
        printf("5. Discharge Patient\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter patient severity/ID: ");
                scanf("%d", &data);
                root = insert_into_bst(root, data);
                break;

            case 2:
                printf("Patients (Sorted): ");
                inorder(root);
                break;

            case 3:
                printf("Preorder: ");
                preorder(root);
                break;

            case 4:
                printf("Postorder: ");
                postorder(root);
                break;

            case 5:
                printf("Enter patient to discharge: ");
                scanf("%d", &data);
                root = delete_from_bst(root, data);
                break;

            case 6:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
