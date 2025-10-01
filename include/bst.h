#ifndef BST_H
#define BST_H

#include <stdexcept>
#include <iostream>
#include <functional>
#include <vector>
#include <queue>

namespace DSLib
{

    /**
     * @brief Generic Binary Search Tree implementation
     * @tparam T Type of elements stored in the tree (must be comparable)
     *
     * Features:
     * - Standard BST operations (insert, search, delete)
     * - Tree traversals (inorder, preorder, postorder, level-order)
     * - Statistics (height, size, min, max)
     * - Template-based for type safety
     * - Iterator support for inorder traversal
     */
    template <typename T>
    class BST
    {
    private:
        /**
         * @brief Node structure for the binary search tree
         */
        struct Node
        {
            T data;
            Node *left;
            Node *right;

            Node(const T &value) : data(value), left(nullptr), right(nullptr) {}
        };

        Node *root; // Root of the tree
        int count;  // Number of nodes in the tree

        /**
         * @brief Recursive helper for insert operation
         */
        Node *insertHelper(Node *node, const T &value)
        {
            if (node == nullptr)
            {
                count++;
                return new Node(value);
            }

            if (value < node->data)
            {
                node->left = insertHelper(node->left, value);
            }
            else if (value > node->data)
            {
                node->right = insertHelper(node->right, value);
            }
            // If value == node->data, don't insert (no duplicates)

            return node;
        }

        /**
         * @brief Recursive helper for search operation
         */
        bool searchHelper(Node *node, const T &value) const
        {
            if (node == nullptr)
            {
                return false;
            }

            if (value == node->data)
            {
                return true;
            }
            else if (value < node->data)
            {
                return searchHelper(node->left, value);
            }
            else
            {
                return searchHelper(node->right, value);
            }
        }

        /**
         * @brief Find the minimum value node in a subtree
         */
        Node *findMin(Node *node) const
        {
            while (node && node->left != nullptr)
            {
                node = node->left;
            }
            return node;
        }

        /**
         * @brief Find the maximum value node in a subtree
         */
        Node *findMax(Node *node) const
        {
            while (node && node->right != nullptr)
            {
                node = node->right;
            }
            return node;
        }

        /**
         * @brief Recursive helper for delete operation
         */
        Node *deleteHelper(Node *node, const T &value)
        {
            if (node == nullptr)
            {
                return node;
            }

            if (value < node->data)
            {
                node->left = deleteHelper(node->left, value);
            }
            else if (value > node->data)
            {
                node->right = deleteHelper(node->right, value);
            }
            else
            {
                // Node to be deleted found
                count--;

                // Case 1: Node with only right child or no child
                if (node->left == nullptr)
                {
                    Node *temp = node->right;
                    delete node;
                    return temp;
                }
                // Case 2: Node with only left child
                else if (node->right == nullptr)
                {
                    Node *temp = node->left;
                    delete node;
                    return temp;
                }

                // Case 3: Node with two children
                Node *temp = findMin(node->right);

                // Copy the inorder successor's data to this node
                node->data = temp->data;

                // Delete the inorder successor
                count++; // Increment because deleteHelper will decrement
                node->right = deleteHelper(node->right, temp->data);
            }
            return node;
        }

        /**
         * @brief Recursive helper for inorder traversal
         */
        void inorderHelper(Node *node, std::function<void(const T &)> visit) const
        {
            if (node != nullptr)
            {
                inorderHelper(node->left, visit);
                visit(node->data);
                inorderHelper(node->right, visit);
            }
        }

        /**
         * @brief Recursive helper for preorder traversal
         */
        void preorderHelper(Node *node, std::function<void(const T &)> visit) const
        {
            if (node != nullptr)
            {
                visit(node->data);
                preorderHelper(node->left, visit);
                preorderHelper(node->right, visit);
            }
        }

        /**
         * @brief Recursive helper for postorder traversal
         */
        void postorderHelper(Node *node, std::function<void(const T &)> visit) const
        {
            if (node != nullptr)
            {
                postorderHelper(node->left, visit);
                postorderHelper(node->right, visit);
                visit(node->data);
            }
        }

        /**
         * @brief Recursive helper for calculating height
         */
        int heightHelper(Node *node) const
        {
            if (node == nullptr)
            {
                return -1; // Height of empty tree is -1
            }

            int leftHeight = heightHelper(node->left);
            int rightHeight = heightHelper(node->right);

            return 1 + std::max(leftHeight, rightHeight);
        }

        /**
         * @brief Recursive helper for destroying the tree
         */
        void destroyTree(Node *node)
        {
            if (node != nullptr)
            {
                destroyTree(node->left);
                destroyTree(node->right);
                delete node;
            }
        }

        /**
         * @brief Recursive helper for copying the tree
         */
        Node *copyTree(Node *node)
        {
            if (node == nullptr)
            {
                return nullptr;
            }

            Node *newNode = new Node(node->data);
            newNode->left = copyTree(node->left);
            newNode->right = copyTree(node->right);
            return newNode;
        }

    public:
        /**
         * @brief Default constructor
         */
        BST() : root(nullptr), count(0) {}

        /**
         * @brief Copy constructor
         */
        BST(const BST &other) : root(nullptr), count(other.count)
        {
            root = copyTree(other.root);
        }

        /**
         * @brief Assignment operator
         */
        BST &operator=(const BST &other)
        {
            if (this != &other)
            {
                clear();
                count = other.count;
                root = copyTree(other.root);
            }
            return *this;
        }

        /**
         * @brief Destructor
         */
        ~BST()
        {
            clear();
        }

        /**
         * @brief Insert a value into the BST
         * @param value Value to insert
         * @complexity O(log n) average, O(n) worst case
         */
        void insert(const T &value)
        {
            root = insertHelper(root, value);
        }

        /**
         * @brief Search for a value in the BST
         * @param value Value to search for
         * @return true if value is found, false otherwise
         * @complexity O(log n) average, O(n) worst case
         */
        bool search(const T &value) const
        {
            return searchHelper(root, value);
        }

        /**
         * @brief Delete a value from the BST
         * @param value Value to delete
         * @return true if value was found and deleted, false otherwise
         * @complexity O(log n) average, O(n) worst case
         */
        bool remove(const T &value)
        {
            if (!search(value))
            {
                return false;
            }
            root = deleteHelper(root, value);
            return true;
        }

        /**
         * @brief Find the minimum value in the BST
         * @return The minimum value
         * @throws std::runtime_error if tree is empty
         * @complexity O(log n) average, O(n) worst case
         */
        const T &findMinimum() const
        {
            if (isEmpty())
            {
                throw std::runtime_error("Tree is empty");
            }
            return findMin(root)->data;
        }

        /**
         * @brief Find the maximum value in the BST
         * @return The maximum value
         * @throws std::runtime_error if tree is empty
         * @complexity O(log n) average, O(n) worst case
         */
        const T &findMaximum() const
        {
            if (isEmpty())
            {
                throw std::runtime_error("Tree is empty");
            }
            return findMax(root)->data;
        }

        /**
         * @brief Perform inorder traversal of the BST
         * @param visit Function to call for each node's value
         * @complexity O(n)
         */
        void inorderTraversal(std::function<void(const T &)> visit) const
        {
            inorderHelper(root, visit);
        }

        /**
         * @brief Perform preorder traversal of the BST
         * @param visit Function to call for each node's value
         * @complexity O(n)
         */
        void preorderTraversal(std::function<void(const T &)> visit) const
        {
            preorderHelper(root, visit);
        }

        /**
         * @brief Perform postorder traversal of the BST
         * @param visit Function to call for each node's value
         * @complexity O(n)
         */
        void postorderTraversal(std::function<void(const T &)> visit) const
        {
            postorderHelper(root, visit);
        }

        /**
         * @brief Perform level-order traversal of the BST
         * @param visit Function to call for each node's value
         * @complexity O(n)
         */
        void levelOrderTraversal(std::function<void(const T &)> visit) const
        {
            if (root == nullptr)
                return;

            std::queue<Node *> q;
            q.push(root);

            while (!q.empty())
            {
                Node *current = q.front();
                q.pop();

                visit(current->data);

                if (current->left != nullptr)
                {
                    q.push(current->left);
                }
                if (current->right != nullptr)
                {
                    q.push(current->right);
                }
            }
        }

        /**
         * @brief Get all values in sorted order (inorder traversal)
         * @return Vector containing all values in sorted order
         * @complexity O(n)
         */
        std::vector<T> getSortedValues() const
        {
            std::vector<T> result;
            inorderTraversal([&result](const T &value)
                             { result.push_back(value); });
            return result;
        }

        /**
         * @brief Check if the BST is empty
         * @return true if tree is empty, false otherwise
         * @complexity O(1)
         */
        bool isEmpty() const
        {
            return root == nullptr;
        }

        /**
         * @brief Get the number of nodes in the BST
         * @return Number of nodes
         * @complexity O(1)
         */
        int size() const
        {
            return count;
        }

        /**
         * @brief Get the height of the BST
         * @return Height of the tree (-1 for empty tree)
         * @complexity O(n)
         */
        int height() const
        {
            return heightHelper(root);
        }

        /**
         * @brief Clear all nodes from the BST
         * @complexity O(n)
         */
        void clear()
        {
            destroyTree(root);
            root = nullptr;
            count = 0;
        }

        /**
         * @brief Display tree structure (for debugging)
         * @param os Output stream
         */
        void display(std::ostream &os = std::cout) const
        {
            os << "BST inorder traversal: ";
            if (isEmpty())
            {
                os << "[empty]";
            }
            else
            {
                os << "[";
                bool first = true;
                inorderTraversal([&os, &first](const T &value)
                                 {
                if (!first) os << ", ";
                os << value;
                first = false; });
                os << "]";
            }
            os << " (size: " << count << ", height: " << height() << ")" << std::endl;
        }

        /**
         * @brief Overloaded stream insertion operator
         */
        friend std::ostream &operator<<(std::ostream &os, const BST<T> &bst)
        {
            bst.display(os);
            return os;
        }

        /**
         * @brief Print tree structure visually
         */
        void printTree(std::ostream &os = std::cout) const
        {
            if (isEmpty())
            {
                os << "Tree is empty" << std::endl;
                return;
            }

            os << "Tree structure:" << std::endl;
            printTreeHelper(root, "", true, os);
        }

    private:
        /**
         * @brief Helper function for visual tree printing
         */
        void printTreeHelper(Node *node, const std::string &prefix, bool isLast, std::ostream &os) const
        {
            if (node != nullptr)
            {
                os << prefix;
                os << (isLast ? "└── " : "├── ");
                os << node->data << std::endl;

                std::string newPrefix = prefix + (isLast ? "    " : "│   ");

                // Print right subtree first (appears at top when rotated)
                if (node->right != nullptr || node->left != nullptr)
                {
                    printTreeHelper(node->right, newPrefix, node->left == nullptr, os);
                    printTreeHelper(node->left, newPrefix, true, os);
                }
            }
        }

    public:
        /**
         * @brief Iterator class for inorder traversal of the BST
         */
        class Iterator
        {
        private:
            std::vector<T> values;
            typename std::vector<T>::const_iterator it;

        public:
            Iterator(const BST<T> *bst, bool isEnd = false)
            {
                if (!isEnd && bst)
                {
                    values = bst->getSortedValues();
                    it = values.begin();
                }
                else
                {
                    it = values.end();
                }
            }

            const T &operator*() const
            {
                return *it;
            }

            Iterator &operator++()
            {
                ++it;
                return *this;
            }

            Iterator operator++(int)
            {
                Iterator temp = *this;
                ++it;
                return temp;
            }

            bool operator==(const Iterator &other) const
            {
                return it == other.it;
            }

            bool operator!=(const Iterator &other) const
            {
                return it != other.it;
            }
        };

        /**
         * @brief Get iterator to the beginning (smallest element)
         */
        Iterator begin() const
        {
            return Iterator(this, false);
        }

        /**
         * @brief Get iterator to the end
         */
        Iterator end() const
        {
            return Iterator(this, true);
        }
    };

} // namespace DSLib

#endif // BST_H