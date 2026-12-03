#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

struct Product
{
    int id;
    char name[50];
    int quantity;
    float price;
    struct Product *next;
};

struct Tree
{
    int id;
    struct Product *product;
    struct Tree *left;
    struct Tree *right;
};

struct Product *head = NULL;
struct Tree *root = NULL;
int count = 0;

struct Tree* insertBST(struct Tree *root, struct Product *p)
{
    if(root == NULL)
    {
        struct Tree *newNode;

        newNode = (struct Tree*)malloc(sizeof(struct Tree));

        if(newNode == NULL)
            return NULL;

        newNode->id = p->id;
        newNode->product = p;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if(p->id < root->id)
        root->left = insertBST(root->left, p);

    else if(p->id > root->id)
        root->right = insertBST(root->right, p);

    return root;
}

struct Product* searchBST(struct Tree *root, int id)
{
    if(root == NULL)
        return NULL;

    if(root->id == id)
        return root->product;

    if(id < root->id)
        return searchBST(root->left, id);

    return searchBST(root->right, id);
}

void addProductData(int id, char name[], int quantity, float price)
{
    struct Product *newProduct;
    struct Product *temp;

    newProduct = (struct Product*)malloc(sizeof(struct Product));

    if(newProduct == NULL)
        return;

    newProduct->id = id;
    strcpy(newProduct->name, name);
    newProduct->quantity = quantity;
    newProduct->price = price;
    newProduct->next = NULL;

    if(head == NULL)
        head = newProduct;
    else
    {
        temp = head;

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newProduct;
    }

    root = insertBST(root, newProduct);
    count++;
}

void loadProducts()
{
    addProductData(101, "Laptop", 10, 55000);
    addProductData(102, "Mouse", 25, 500);
    addProductData(103, "Keyboard", 15, 1200);
    addProductData(104, "Monitor", 8, 9000);
    addProductData(105, "Headphones", 20, 1500);
    addProductData(106, "USB", 30, 400);
    addProductData(107, "Printer", 5, 12000);
    addProductData(108, "Webcam", 12, 2200);
}

void addProduct()
{
    int id, quantity;
    float price;
    char name[50];

    if(count >= MAX)
    {
        printf("Inventory is full!\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &id);

    if(searchBST(root, id) != NULL)
    {
        printf("Product ID already exists!\n");
        return;
    }

    printf("Enter Product Name: ");
    scanf("%49s", name);

    printf("Enter Quantity: ");
    scanf("%d", &quantity);

    printf("Enter Price: ");
    scanf("%f", &price);

    if(quantity < 0 || price < 0)
    {
        printf("Invalid quantity or price!\n");
        return;
    }

    addProductData(id, name, quantity, price);

    printf("Product Added Successfully!\n");
}

void displayProducts()
{
    struct Product *temp;

    temp = head;

    printf("\nID\tName\t\tQuantity\tPrice\n");
    printf("---------------------------------------------\n");

    while(temp != NULL)
    {
        printf("%d\t%-15s\t%d\t\t%.2f\n",
               temp->id,
               temp->name,
               temp->quantity,
               temp->price);

        temp = temp->next;
    }
}

void searchByID()
{
    int id;
    struct Product *temp;

    printf("Enter Product ID: ");
    scanf("%d", &id);

    temp = searchBST(root, id);

    if(temp == NULL)
        printf("Product Not Found!\n");
    else
    {
        printf("\nProduct Found!\n");
        printf("ID: %d\n", temp->id);
        printf("Name: %s\n", temp->name);
        printf("Quantity: %d\n", temp->quantity);
        printf("Price: %.2f\n", temp->price);
    }
}

void searchByName()
{
    char name[50];
    struct Product *temp;
    int found = 0;

    printf("Enter Product Name: ");
    scanf("%49s", name);

    temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->name, name) == 0)
        {
            printf("\nProduct Found!\n");
            printf("ID: %d\n", temp->id);
            printf("Quantity: %d\n", temp->quantity);
            printf("Price: %.2f\n", temp->price);

            found = 1;
            break;
        }

        temp = temp->next;
    }

    if(found == 0)
        printf("Product Not Found!\n");
}

void sortByPrice()
{
    struct Product *arr[MAX];
    struct Product *temp;
    struct Product *swap;
    int i, j;

    temp = head;

    for(i = 0; i < count; i++)
    {
        arr[i] = temp;
        temp = temp->next;
    }

    for(i = 0; i < count - 1; i++)
    {
        for(j = 0; j < count - i - 1; j++)
        {
            if(arr[j]->price > arr[j+1]->price)
            {
                swap = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = swap;
            }
        }
    }

    printf("\nProducts Sorted By Price:\n");
    printf("\nID\tName\t\tPrice\n");

    for(i = 0; i < count; i++)
    {
        printf("%d\t%-15s\t%.2f\n",
               arr[i]->id,
               arr[i]->name,
               arr[i]->price);
    }
}

void displayBST(struct Tree *root)
{
    if(root == NULL)
        return;

    displayBST(root->left);
    printf("%d ", root->id);
    displayBST(root->right);
}

int main()
{
    int choice;

    loadProducts();

    do
    {
        printf("\n\n");
        printf("=================================\n");
        printf("   INVENTORY MANAGEMENT SYSTEM\n");
        printf("=================================\n");

        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Search Product By ID\n");
        printf("4. Search Product By Name\n");
        printf("5. Sort Products By Price\n");
        printf("6. Display BST\n");
        printf("0. Exit\n");

        printf("=================================\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addProduct();
                break;

            case 2:
                displayProducts();
                break;

            case 3:
                searchByID();
                break;

            case 4:
                searchByName();
                break;

            case 5:
                sortByPrice();
                break;

            case 6:
                printf("\nBST Inorder Traversal:\n");
                displayBST(root);
                printf("\n");
                break;

            case 0:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 0);

    return 0;
}
