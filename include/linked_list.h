#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdexcept>
#include <iostream>
#include <functional>

namespace DSLib
{

    /**
     * @brief Generic Singly Linked List implementation
     * @tparam T Type of elements stored in the list
     *
     * Features:
     * - Dynamic memory management
     * - Insert at beginning, end, or specific position
     * - Delete by value or position
     * - Search functionality
     * - Iterator support for STL-style traversal
     * - Template-based for type safety
     */
    template <typename T>
    class LinkedList
    {
    private:
        /**
         * @brief Node structure for the linked list
         */
        struct Node
        {
            T data;
            Node *next;

            Node(const T &value) : data(value), next(nullptr) {}
        };

        Node *head; // Pointer to the first node
        Node *tail; // Pointer to the last node (for O(1) append)
        int count;  // Number of elements in the list

    public:
        /**
         * @brief Default constructor
         */
        LinkedList() : head(nullptr), tail(nullptr), count(0) {}

        /**
         * @brief Copy constructor
         */
        LinkedList(const LinkedList &other) : head(nullptr), tail(nullptr), count(0)
        {
            Node *current = other.head;
            while (current != nullptr)
            {
                insertAtEnd(current->data);
                current = current->next;
            }
        }

        /**
         * @brief Assignment operator
         */
        LinkedList &operator=(const LinkedList &other)
        {
            if (this != &other)
            {
                clear();

                Node *current = other.head;
                while (current != nullptr)
                {
                    insertAtEnd(current->data);
                    current = current->next;
                }
            }
            return *this;
        }

        /**
         * @brief Destructor
         */
        ~LinkedList()
        {
            clear();
        }

        /**
         * @brief Insert element at the beginning of the list
         * @param element Element to insert
         * @complexity O(1)
         */
        void insertAtBeginning(const T &element)
        {
            Node *newNode = new Node(element);

            if (head == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                newNode->next = head;
                head = newNode;
            }
            count++;
        }

        /**
         * @brief Insert element at the end of the list
         * @param element Element to insert
         * @complexity O(1)
         */
        void insertAtEnd(const T &element)
        {
            Node *newNode = new Node(element);

            if (head == nullptr)
            {
                head = tail = newNode;
            }
            else
            {
                tail->next = newNode;
                tail = newNode;
            }
            count++;
        }

        /**
         * @brief Insert element at specified position
         * @param position Position to insert at (0-based indexing)
         * @param element Element to insert
         * @throws std::out_of_range if position is invalid
         * @complexity O(n)
         */
        void insertAtPosition(int position, const T &element)
        {
            if (position < 0 || position > count)
            {
                throw std::out_of_range("Position out of range");
            }

            if (position == 0)
            {
                insertAtBeginning(element);
                return;
            }

            if (position == count)
            {
                insertAtEnd(element);
                return;
            }

            Node *newNode = new Node(element);
            Node *current = head;

            // Traverse to position - 1
            for (int i = 0; i < position - 1; ++i)
            {
                current = current->next;
            }

            newNode->next = current->next;
            current->next = newNode;
            count++;
        }

        /**
         * @brief Delete first occurrence of element
         * @param element Element to delete
         * @return true if element was found and deleted, false otherwise
         * @complexity O(n)
         */
        bool deleteByValue(const T &element)
        {
            if (head == nullptr)
            {
                return false;
            }

            // If element is at the head
            if (head->data == element)
            {
                Node *temp = head;
                head = head->next;
                if (head == nullptr)
                { // List becomes empty
                    tail = nullptr;
                }
                delete temp;
                count--;
                return true;
            }

            // Search for element in the rest of the list
            Node *current = head;
            while (current->next != nullptr && current->next->data != element)
            {
                current = current->next;
            }

            if (current->next != nullptr)
            {
                Node *nodeToDelete = current->next;
                current->next = nodeToDelete->next;

                // Update tail if we're deleting the last node
                if (nodeToDelete == tail)
                {
                    tail = current;
                }

                delete nodeToDelete;
                count--;
                return true;
            }

            return false; // Element not found
        }

        /**
         * @brief Delete element at specified position
         * @param position Position to delete from (0-based indexing)
         * @return The deleted element
         * @throws std::out_of_range if position is invalid
         * @complexity O(n)
         */
        T deleteAtPosition(int position)
        {
            if (position < 0 || position >= count)
            {
                throw std::out_of_range("Position out of range");
            }

            if (position == 0)
            {
                T data = head->data;
                Node *temp = head;
                head = head->next;
                if (head == nullptr)
                { // List becomes empty
                    tail = nullptr;
                }
                delete temp;
                count--;
                return data;
            }

            Node *current = head;
            for (int i = 0; i < position - 1; ++i)
            {
                current = current->next;
            }

            Node *nodeToDelete = current->next;
            T data = nodeToDelete->data;
            current->next = nodeToDelete->next;

            // Update tail if we're deleting the last node
            if (nodeToDelete == tail)
            {
                tail = current;
            }

            delete nodeToDelete;
            count--;
            return data;
        }

        /**
         * @brief Search for an element in the list
         * @param element Element to search for
         * @return Position of element (0-based), or -1 if not found
         * @complexity O(n)
         */
        int search(const T &element) const
        {
            Node *current = head;
            int position = 0;

            while (current != nullptr)
            {
                if (current->data == element)
                {
                    return position;
                }
                current = current->next;
                position++;
            }

            return -1; // Element not found
        }

        /**
         * @brief Get element at specified position
         * @param position Position to get element from (0-based indexing)
         * @return Reference to the element
         * @throws std::out_of_range if position is invalid
         * @complexity O(n)
         */
        const T &get(int position) const
        {
            if (position < 0 || position >= count)
            {
                throw std::out_of_range("Position out of range");
            }

            Node *current = head;
            for (int i = 0; i < position; ++i)
            {
                current = current->next;
            }

            return current->data;
        }

        /**
         * @brief Get modifiable element at specified position
         * @param position Position to get element from (0-based indexing)
         * @return Reference to the element
         * @throws std::out_of_range if position is invalid
         * @complexity O(n)
         */
        T &get(int position)
        {
            if (position < 0 || position >= count)
            {
                throw std::out_of_range("Position out of range");
            }

            Node *current = head;
            for (int i = 0; i < position; ++i)
            {
                current = current->next;
            }

            return current->data;
        }

        /**
         * @brief Overloaded subscript operator
         */
        const T &operator[](int position) const
        {
            return get(position);
        }

        /**
         * @brief Overloaded subscript operator (modifiable)
         */
        T &operator[](int position)
        {
            return get(position);
        }

        /**
         * @brief Check if the list is empty
         * @return true if list is empty, false otherwise
         * @complexity O(1)
         */
        bool isEmpty() const
        {
            return head == nullptr;
        }

        /**
         * @brief Get the number of elements in the list
         * @return Number of elements
         * @complexity O(1)
         */
        int size() const
        {
            return count;
        }

        /**
         * @brief Clear all elements from the list
         * @complexity O(n)
         */
        void clear()
        {
            while (head != nullptr)
            {
                Node *temp = head;
                head = head->next;
                delete temp;
            }
            tail = nullptr;
            count = 0;
        }

        /**
         * @brief Reverse the linked list
         * @complexity O(n)
         */
        void reverse()
        {
            if (head == nullptr || head->next == nullptr)
            {
                return;
            }

            tail = head; // Old head becomes new tail
            Node *prev = nullptr;
            Node *current = head;
            Node *next = nullptr;

            while (current != nullptr)
            {
                next = current->next;
                current->next = prev;
                prev = current;
                current = next;
            }

            head = prev;
        }

        /**
         * @brief Apply a function to each element in the list
         * @param func Function to apply
         * @complexity O(n)
         */
        void forEach(std::function<void(T &)> func)
        {
            Node *current = head;
            while (current != nullptr)
            {
                func(current->data);
                current = current->next;
            }
        }

        /**
         * @brief Apply a function to each element in the list (const version)
         * @param func Function to apply
         * @complexity O(n)
         */
        void forEach(std::function<void(const T &)> func) const
        {
            Node *current = head;
            while (current != nullptr)
            {
                func(current->data);
                current = current->next;
            }
        }

        /**
         * @brief Display list contents (for debugging)
         * @param os Output stream
         */
        void display(std::ostream &os = std::cout) const
        {
            os << "LinkedList: ";
            if (isEmpty())
            {
                os << "[empty]";
            }
            else
            {
                os << "[";
                Node *current = head;
                while (current != nullptr)
                {
                    os << current->data;
                    if (current->next != nullptr)
                        os << " -> ";
                    current = current->next;
                }
                os << "]";
            }
            os << " (size: " << count << ")" << std::endl;
        }

        /**
         * @brief Overloaded stream insertion operator
         */
        friend std::ostream &operator<<(std::ostream &os, const LinkedList<T> &list)
        {
            list.display(os);
            return os;
        }

        /**
         * @brief Iterator class for traversing the linked list
         */
        class Iterator
        {
        private:
            Node *current;

        public:
            Iterator(Node *node) : current(node) {}

            const T &operator*() const
            {
                if (current == nullptr)
                {
                    throw std::runtime_error("Iterator dereferencing null pointer");
                }
                return current->data;
            }

            T &operator*()
            {
                if (current == nullptr)
                {
                    throw std::runtime_error("Iterator dereferencing null pointer");
                }
                return current->data;
            }

            Iterator &operator++()
            {
                if (current != nullptr)
                {
                    current = current->next;
                }
                return *this;
            }

            Iterator operator++(int)
            {
                Iterator temp = *this;
                ++(*this);
                return temp;
            }

            bool operator==(const Iterator &other) const
            {
                return current == other.current;
            }

            bool operator!=(const Iterator &other) const
            {
                return current != other.current;
            }
        };

        /**
         * @brief Get iterator to the beginning of the list
         */
        Iterator begin()
        {
            return Iterator(head);
        }

        /**
         * @brief Get iterator to the end of the list
         */
        Iterator end()
        {
            return Iterator(nullptr);
        }

        /**
         * @brief Get const iterator to the beginning of the list
         */
        Iterator begin() const
        {
            return Iterator(head);
        }

        /**
         * @brief Get const iterator to the end of the list
         */
        Iterator end() const
        {
            return Iterator(nullptr);
        }
    };

} // namespace DSLib

#endif // LINKED_LIST_H