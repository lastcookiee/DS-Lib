#ifndef QUEUE_H
#define QUEUE_H

#include <stdexcept>
#include <iostream>

namespace DSLib
{

    /**
     * @brief Generic Queue implementation using circular array
     * @tparam T Type of elements stored in the queue
     *
     * Features:
     * - Circular array implementation for space efficiency
     * - Dynamic resizing when needed
     * - Exception handling for underflow
     * - Template-based for type safety
     * - O(1) enqueue/dequeue operations
     */
    template <typename T>
    class Queue
    {
    private:
        T *data;        // Dynamic array to store elements
        int frontIndex; // Index of the front element
        int rearIndex;  // Index of the rear element
        int count;      // Number of elements in queue
        int capacity;   // Current capacity of the queue

        static const int INITIAL_CAPACITY = 10;
        static const int GROWTH_FACTOR = 2;

        /**
         * @brief Resize the queue when capacity is exceeded
         */
        void resize()
        {
            int newCapacity = capacity * GROWTH_FACTOR;
            T *newData = new T[newCapacity];

            // Copy existing elements in order
            for (int i = 0; i < count; ++i)
            {
                newData[i] = data[(frontIndex + i) % capacity];
            }

            delete[] data;
            data = newData;
            frontIndex = 0;
            rearIndex = (count == 0) ? -1 : count - 1;
            capacity = newCapacity;
        }

    public:
        /**
         * @brief Default constructor
         */
        Queue() : data(new T[INITIAL_CAPACITY]), frontIndex(0), rearIndex(-1),
                  count(0), capacity(INITIAL_CAPACITY) {}

        /**
         * @brief Constructor with initial capacity
         * @param initialCapacity Initial capacity of the queue
         */
        explicit Queue(int initialCapacity)
            : data(new T[initialCapacity]), frontIndex(0), rearIndex(-1),
              count(0), capacity(initialCapacity)
        {
            if (initialCapacity <= 0)
            {
                throw std::invalid_argument("Initial capacity must be positive");
            }
        }

        /**
         * @brief Copy constructor
         */
        Queue(const Queue &other)
            : data(new T[other.capacity]), frontIndex(0), rearIndex(-1),
              count(other.count), capacity(other.capacity)
        {

            // Copy elements in order
            for (int i = 0; i < count; ++i)
            {
                data[i] = other.data[(other.frontIndex + i) % other.capacity];
            }

            if (count > 0)
            {
                rearIndex = count - 1;
            }
        }

        /**
         * @brief Assignment operator
         */
        Queue &operator=(const Queue &other)
        {
            if (this != &other)
            {
                delete[] data;

                capacity = other.capacity;
                count = other.count;
                frontIndex = 0;
                rearIndex = (count == 0) ? -1 : count - 1;
                data = new T[capacity];

                // Copy elements in order
                for (int i = 0; i < count; ++i)
                {
                    data[i] = other.data[(other.frontIndex + i) % other.capacity];
                }
            }
            return *this;
        }

        /**
         * @brief Destructor
         */
        ~Queue()
        {
            delete[] data;
        }

        /**
         * @brief Add an element to the rear of the queue
         * @param element Element to enqueue
         * @complexity O(1) amortized
         */
        void enqueue(const T &element)
        {
            if (count >= capacity)
            {
                resize();
            }

            rearIndex = (rearIndex + 1) % capacity;
            data[rearIndex] = element;
            count++;
        }

        /**
         * @brief Remove and return the front element
         * @return The dequeued element
         * @throws std::underflow_error if queue is empty
         * @complexity O(1)
         */
        T dequeue()
        {
            if (isEmpty())
            {
                throw std::underflow_error("Queue underflow: cannot dequeue from empty queue");
            }

            T result = data[frontIndex];
            frontIndex = (frontIndex + 1) % capacity;
            count--;

            // Reset indices if queue becomes empty
            if (count == 0)
            {
                frontIndex = 0;
                rearIndex = -1;
            }

            return result;
        }

        /**
         * @brief Get the front element without removing it
         * @return Reference to the front element
         * @throws std::underflow_error if queue is empty
         * @complexity O(1)
         */
        const T &front() const
        {
            if (isEmpty())
            {
                throw std::underflow_error("Queue underflow: cannot access front of empty queue");
            }
            return data[frontIndex];
        }

        /**
         * @brief Get a modifiable reference to the front element
         * @return Reference to the front element
         * @throws std::underflow_error if queue is empty
         * @complexity O(1)
         */
        T &front()
        {
            if (isEmpty())
            {
                throw std::underflow_error("Queue underflow: cannot access front of empty queue");
            }
            return data[frontIndex];
        }

        /**
         * @brief Get the rear element without removing it
         * @return Reference to the rear element
         * @throws std::underflow_error if queue is empty
         * @complexity O(1)
         */
        const T &rear() const
        {
            if (isEmpty())
            {
                throw std::underflow_error("Queue underflow: cannot access rear of empty queue");
            }
            return data[rearIndex];
        }

        /**
         * @brief Get a modifiable reference to the rear element
         * @return Reference to the rear element
         * @throws std::underflow_error if queue is empty
         * @complexity O(1)
         */
        T &rear()
        {
            if (isEmpty())
            {
                throw std::underflow_error("Queue underflow: cannot access rear of empty queue");
            }
            return data[rearIndex];
        }

        /**
         * @brief Check if the queue is empty
         * @return true if queue is empty, false otherwise
         * @complexity O(1)
         */
        bool isEmpty() const
        {
            return count == 0;
        }

        /**
         * @brief Check if the queue is full (at capacity)
         * @return true if queue is full, false otherwise
         * @complexity O(1)
         */
        bool isFull() const
        {
            return count == capacity;
        }

        /**
         * @brief Get the number of elements in the queue
         * @return Number of elements
         * @complexity O(1)
         */
        int size() const
        {
            return count;
        }

        /**
         * @brief Get the current capacity of the queue
         * @return Current capacity
         * @complexity O(1)
         */
        int getCapacity() const
        {
            return capacity;
        }

        /**
         * @brief Clear all elements from the queue
         * @complexity O(1)
         */
        void clear()
        {
            frontIndex = 0;
            rearIndex = -1;
            count = 0;
        }

        /**
         * @brief Display queue contents (for debugging)
         * @param os Output stream
         */
        void display(std::ostream &os = std::cout) const
        {
            os << "Queue (front to rear): ";
            if (isEmpty())
            {
                os << "[empty]";
            }
            else
            {
                os << "[";
                for (int i = 0; i < count; ++i)
                {
                    int index = (frontIndex + i) % capacity;
                    os << data[index];
                    if (i < count - 1)
                        os << ", ";
                }
                os << "]";
            }
            os << " (size: " << count << ", capacity: " << capacity << ")" << std::endl;
        }

        /**
         * @brief Overloaded stream insertion operator
         */
        friend std::ostream &operator<<(std::ostream &os, const Queue<T> &queue)
        {
            queue.display(os);
            return os;
        }

        /**
         * @brief Iterator class for traversing the queue
         */
        class Iterator
        {
        private:
            const Queue<T> *queue;
            int currentIndex;
            int position;

        public:
            Iterator(const Queue<T> *q, int pos)
                : queue(q), position(pos)
            {
                if (pos < queue->count)
                {
                    currentIndex = (queue->frontIndex + pos) % queue->capacity;
                }
                else
                {
                    currentIndex = -1; // End iterator
                }
            }

            const T &operator*() const
            {
                if (position >= queue->count)
                {
                    throw std::out_of_range("Iterator out of range");
                }
                return queue->data[currentIndex];
            }

            Iterator &operator++()
            {
                position++;
                if (position < queue->count)
                {
                    currentIndex = (queue->frontIndex + position) % queue->capacity;
                }
                else
                {
                    currentIndex = -1;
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
                return queue == other.queue && position == other.position;
            }

            bool operator!=(const Iterator &other) const
            {
                return !(*this == other);
            }
        };

        /**
         * @brief Get iterator to the beginning of the queue
         */
        Iterator begin() const
        {
            return Iterator(this, 0);
        }

        /**
         * @brief Get iterator to the end of the queue
         */
        Iterator end() const
        {
            return Iterator(this, count);
        }
    };

} // namespace DSLib

#endif // QUEUE_H