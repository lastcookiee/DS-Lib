#ifndef STACK_H
#define STACK_H

#include <stdexcept>
#include <iostream>

namespace DSLib
{

    /**
     * @brief Generic Stack implementation using dynamic array
     * @tparam T Type of elements stored in the stack
     *
     * Features:
     * - Dynamic resizing
     * - Exception handling for underflow
     * - Template-based for type safety
     * - O(1) amortized push/pop operations
     */
    template <typename T>
    class Stack
    {
    private:
        T *data;      // Dynamic array to store elements
        int topIndex; // Index of the top element
        int capacity; // Current capacity of the stack

        static const int INITIAL_CAPACITY = 10;
        static const int GROWTH_FACTOR = 2;

        /**
         * @brief Resize the stack when capacity is exceeded
         */
        void resize()
        {
            int newCapacity = capacity * GROWTH_FACTOR;
            T *newData = new T[newCapacity];

            // Copy existing elements
            for (int i = 0; i <= topIndex; ++i)
            {
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;
            capacity = newCapacity;
        }

    public:
        /**
         * @brief Default constructor
         */
        Stack() : data(new T[INITIAL_CAPACITY]), topIndex(-1), capacity(INITIAL_CAPACITY) {}

        /**
         * @brief Constructor with initial capacity
         * @param initialCapacity Initial capacity of the stack
         */
        explicit Stack(int initialCapacity)
            : data(new T[initialCapacity]), topIndex(-1), capacity(initialCapacity)
        {
            if (initialCapacity <= 0)
            {
                throw std::invalid_argument("Initial capacity must be positive");
            }
        }

        /**
         * @brief Copy constructor
         */
        Stack(const Stack &other)
            : data(new T[other.capacity]), topIndex(other.topIndex), capacity(other.capacity)
        {
            for (int i = 0; i <= topIndex; ++i)
            {
                data[i] = other.data[i];
            }
        }

        /**
         * @brief Assignment operator
         */
        Stack &operator=(const Stack &other)
        {
            if (this != &other)
            {
                delete[] data;

                capacity = other.capacity;
                topIndex = other.topIndex;
                data = new T[capacity];

                for (int i = 0; i <= topIndex; ++i)
                {
                    data[i] = other.data[i];
                }
            }
            return *this;
        }

        /**
         * @brief Destructor
         */
        ~Stack()
        {
            delete[] data;
        }

        /**
         * @brief Push an element onto the stack
         * @param element Element to push
         * @complexity O(1) amortized
         */
        void push(const T &element)
        {
            if (topIndex + 1 >= capacity)
            {
                resize();
            }
            data[++topIndex] = element;
        }

        /**
         * @brief Pop an element from the stack
         * @return The popped element
         * @throws std::underflow_error if stack is empty
         * @complexity O(1)
         */
        T pop()
        {
            if (isEmpty())
            {
                throw std::underflow_error("Stack underflow: cannot pop from empty stack");
            }
            return data[topIndex--];
        }

        /**
         * @brief Peek at the top element without removing it
         * @return Reference to the top element
         * @throws std::underflow_error if stack is empty
         * @complexity O(1)
         */
        const T &peek() const
        {
            if (isEmpty())
            {
                throw std::underflow_error("Stack underflow: cannot peek empty stack");
            }
            return data[topIndex];
        }

        /**
         * @brief Get a modifiable reference to the top element
         * @return Reference to the top element
         * @throws std::underflow_error if stack is empty
         * @complexity O(1)
         */
        T &top()
        {
            if (isEmpty())
            {
                throw std::underflow_error("Stack underflow: cannot access top of empty stack");
            }
            return data[topIndex];
        }

        /**
         * @brief Check if the stack is empty
         * @return true if stack is empty, false otherwise
         * @complexity O(1)
         */
        bool isEmpty() const
        {
            return topIndex == -1;
        }

        /**
         * @brief Get the number of elements in the stack
         * @return Number of elements
         * @complexity O(1)
         */
        int size() const
        {
            return topIndex + 1;
        }

        /**
         * @brief Get the current capacity of the stack
         * @return Current capacity
         * @complexity O(1)
         */
        int getCapacity() const
        {
            return capacity;
        }

        /**
         * @brief Clear all elements from the stack
         * @complexity O(1)
         */
        void clear()
        {
            topIndex = -1;
        }

        /**
         * @brief Display stack contents (for debugging)
         * @param os Output stream
         */
        void display(std::ostream &os = std::cout) const
        {
            os << "Stack (top to bottom): ";
            if (isEmpty())
            {
                os << "[empty]";
            }
            else
            {
                os << "[";
                for (int i = topIndex; i >= 0; --i)
                {
                    os << data[i];
                    if (i > 0)
                        os << ", ";
                }
                os << "]";
            }
            os << " (size: " << size() << ", capacity: " << capacity << ")" << std::endl;
        }

        /**
         * @brief Overloaded stream insertion operator
         */
        friend std::ostream &operator<<(std::ostream &os, const Stack<T> &stack)
        {
            stack.display(os);
            return os;
        }
    };

} // namespace DSLib

#endif // STACK_H