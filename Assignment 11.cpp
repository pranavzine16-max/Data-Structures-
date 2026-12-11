#include <iostream>
#include <queue>
using namespace std;

// Product Node
class Product
{
public:
    int productID;
    string productName;
    int quantity;

    Product *left, *right;

    Product(int id, string name, int qty)
    {
        productID = id;
        productName = name;
        quantity = qty;
        left = right = NULL;
    }
};

// Insert Product
Product* insert(Product* root, int id, string name, int qty)
{
    if (root == NULL)
        return new Product(id, name, qty);

    if (id < root->productID)
        root->left = insert(root->left, id, name, qty);
    else
        root->right = insert(root->right, id, name, qty);

    return root;
}

// Search Product
Product* search(Product* root, int id)
{
    if (root == NULL || root->productID == id)
        return root;

    if (id < root->productID)
        return search(root->left, id);

    return search(root->right, id);
}

// Preorder Traversal
void preorder(Product* root)
{
    if (root)
    {
        cout << root->productID << "-" << root->productName << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

// Inorder Traversal
void inorder(Product* root)
{
    if (root)
    {
        inorder(root->left);
        cout << root->productID << "-" << root->productName << " ";
        inorder(root->right);
    }
}

// Postorder Traversal
void postorder(Product* root)
{
    if (root)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->productID << "-" << root->productName << " ";
    }
}

// Level Order Traversal
void levelorder(Product* root)
{
    if (!root)
        return;

    queue<Product*> q;
    q.push(root);

    while (!q.empty())
    {
        Product* temp = q.front();
        q.pop();

        cout << temp->productID << "-" << temp->productName << " ";

        if (temp->left)
            q.push(temp->left);

        if (temp->right)
            q.push(temp->right);
    }
}

// Max Heap for Restocking
priority_queue<pair<int, string>> restockHeap;

int main()
{
    Product* root = NULL;

    root = insert(root, 101, "Laptop", 20);
    root = insert(root, 103, "Mouse", 50);
    root = insert(root, 102, "Keyboard", 30);

    cout << "Inorder Report: ";
    inorder(root);

    cout << "\nPreorder Report: ";
    preorder(root);

    cout << "\nPostorder Report: ";
    postorder(root);

    cout << "\nLevel Order Report: ";
    levelorder(root);

    // Search Product
    int searchID = 102;

    Product* found = search(root, searchID);

    if (found)
        cout << "\n\nProduct Found: "
             << found->productName;
    else
        cout << "\nProduct Not Found";

    // Restocking Requests in Heap
    restockHeap.push({90, "Laptop"});
    restockHeap.push({70, "Mouse"});
    restockHeap.push({95, "Keyboard"});

    cout << "\nUrgent Restock Item: "
         << restockHeap.top().second;

    return 0;
}
