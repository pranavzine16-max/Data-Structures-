#include <iostream>
#include <queue>
using namespace std;

// BST Node
class Product
{
public:
    int id;
    string name;
    Product *left, *right;

    Product(int i, string n)
    {
        id = i;
        name = n;
        left = right = NULL;
    }
};

// Insert Product
Product* insert(Product* root, int id, string name)
{
    if (root == NULL)
        return new Product(id, name);

    if (id < root->id)
        root->left = insert(root->left, id, name);
    else
        root->right = insert(root->right, id, name);

    return root;
}

// Search Product
Product* search(Product* root, int id)
{
    if (root == NULL || root->id == id)
        return root;

    if (id < root->id)
        return search(root->left, id);

    return search(root->right, id);
}

// Preorder
void preorder(Product* root)
{
    if (root)
    {
        cout << root->id << " " << root->name << endl;
        preorder(root->left);
        preorder(root->right);
    }
}

// Inorder
void inorder(Product* root)
{
    if (root)
    {
        inorder(root->left);
        cout << root->id << " " << root->name << endl;
        inorder(root->right);
    }
}

// Postorder
void postorder(Product* root)
{
    if (root)
    {
        postorder(root->left);
        postorder(root->right);
        cout << root->id << " " << root->name << endl;
    }
}

// Level Order
void levelorder(Product* root)
{
    if (!root) return;

    queue<Product*> q;
    q.push(root);

    while (!q.empty())
    {
        Product* temp = q.front();
        q.pop();

        cout << temp->id << " " << temp->name << endl;

        if (temp->left)
            q.push(temp->left);

        if (temp->right)
            q.push(temp->right);
    }
}

int main()
{
    Product* root = NULL;

    // Insert Products
    root = insert(root, 101, "Laptop");
    root = insert(root, 103, "Mouse");
    root = insert(root, 102, "Keyboard");

    cout << "INORDER REPORT\n";
    inorder(root);

    cout << "\nPREORDER REPORT\n";
    preorder(root);

    cout << "\nPOSTORDER REPORT\n";
    postorder(root);

    cout << "\nLEVEL ORDER REPORT\n";
    levelorder(root);

    // Search Product
    int pid = 102;
    Product* p = search(root, pid);

    if (p)
        cout << "\nProduct Found: " << p->name;
    else
        cout << "\nProduct Not Found";

    // Binary Heap for Restocking
    priority_queue<pair<int, string>> heap;

    heap.push({90, "Keyboard"});
    heap.push({70, "Mouse"});
    heap.push({95, "Laptop"});

    cout << "\nUrgent Restock Item: "
         << heap.top().second;

    return 0;
}
