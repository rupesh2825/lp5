#include<iostream>
#include<stdlib.h>
#include<queue>
#include<omp.h>

using namespace std;

class node
{
public:
    node *left, *right;
    int data;
};

node* insert(node*, int);
void bfs(node*);

node* insert(node *root, int data)
{
    // If tree is empty
    if (!root)
    {
        root = new node;
        root->left = NULL;
        root->right = NULL;
        root->data = data;

        return root;
    }

    queue<node*> q;
    q.push(root);

    while (!q.empty())
    {
        node *temp = q.front();
        q.pop();

        // Insert at left
        if (temp->left == NULL)
        {
            temp->left = new node;
            temp->left->left = NULL;
            temp->left->right = NULL;
            temp->left->data = data;

            return root;
        }
        else
        {
            q.push(temp->left);
        }

        // Insert at right
        if (temp->right == NULL)
        {
            temp->right = new node;
            temp->right->left = NULL;
            temp->right->right = NULL;
            temp->right->data = data;

            return root;
        }
        else
        {
            q.push(temp->right);
        }
    }

    return root;
}

// -----------------------------------
// Parallel BFS using OpenMP
// -----------------------------------
void bfs(node *head)
{
    if (head == NULL)
        return;

    queue<node*> q;
    q.push(head);

    int qSize;

    cout << "\nParallel BFS Traversal:\n";

    while (!q.empty())
    {
        qSize = q.size();

#pragma omp parallel for
        for (int i = 0; i < qSize; i++)
        {
            node* currNode;

#pragma omp critical
            {
                currNode = q.front();
                q.pop();

                cout << currNode->data << " ";
            }

#pragma omp critical
            {
                // Push left child
                if (currNode->left)
                    q.push(currNode->left);

                // Push right child
                if (currNode->right)
                    q.push(currNode->right);
            }
        }
    }
}

// -----------------------------------
// Main Function
// -----------------------------------
int main()
{
    node *root = NULL;

    int data;
    char ans;

    do
    {
        cout << "\nEnter data: ";
        cin >> data;

        root = insert(root, data);

        cout << "Do you want to insert one more node? (y/n): ";
        cin >> ans;

    } while (ans == 'y' || ans == 'Y');

    bfs(root);

    return 0;
}