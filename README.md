# DS-Lib: Custom Data Structure Library

[![C++](https://img.shields.io/badge/C%2B%2B-11%20or%20later-blue.svg)](https://en.cppreference.com/w/cpp/11)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Build Status](https://img.shields.io/badge/build-passing-brightgreen.svg)](README.md)

A comprehensive, templated C++ library implementing fundamental data structures with modern C++ practices. DS-Lib provides efficient, generic implementations of Stack, Queue, LinkedList, Binary Search Tree (BST), and HashMap data structures.

## 🚀 Features

- **Template-based**: Generic implementations that work with any data type
- **STL-compatible**: Modern C++ iterators and standard library integration
- **Exception safety**: Robust error handling and RAII principles
- **Comprehensive**: Full feature set for each data structure
- **Well-documented**: Extensive inline documentation and examples
- **Header-only**: Easy integration into existing projects

## 📋 Table of Contents

- [Quick Start](#-quick-start)
- [Data Structures](#-data-structures)
- [Usage Examples](#-usage-examples)
- [Complexity Analysis](#-complexity-analysis)
- [Demo Applications](#-demo-applications)
- [Building and Testing](#-building-and-testing)
- [API Reference](#-api-reference)
- [Contributing](#-contributing)
- [License](#-license)

## 🏁 Quick Start

### Installation

1. Clone the repository:

```bash
git clone https://github.com/yourusername/DS-Lib.git
cd DS-Lib
```

2. Include the headers in your C++ project:

```cpp
#include "include/stack.h"
#include "include/queue.h"
#include "include/linked_list.h"
#include "include/bst.h"
#include "include/hashmap.h"

using namespace DSLib;
```

### Basic Usage

```cpp
#include <iostream>
#include "include/stack.h"

int main() {
    DSLib::Stack<int> stack;

    stack.push(10);
    stack.push(20);
    stack.push(30);

    std::cout << "Top element: " << stack.peek() << std::endl;  // Output: 30
    std::cout << "Popped: " << stack.pop() << std::endl;       // Output: 30

    stack.display();  // Output: Stack contents: [10, 20]

    return 0;
}
```

## 📊 Data Structures

### 1. Stack (`stack.h`)

A Last-In-First-Out (LIFO) data structure implemented using dynamic arrays.

**Key Features:**

- Dynamic resizing with geometric growth
- Exception-safe operations
- Memory-efficient with RAII
- Template-based for any data type

### 2. Queue (`queue.h`)

A First-In-First-Out (FIFO) data structure implemented using circular arrays.

**Key Features:**

- Circular array implementation for efficiency
- STL-compatible iterators
- Automatic capacity management
- Front and rear access methods

### 3. LinkedList (`linked_list.h`)

A dynamic linear data structure with node-based implementation.

**Key Features:**

- Singly linked list with comprehensive operations
- Position-based insertion and deletion
- STL-style iterators for range-based loops
- Functional programming support with forEach

### 4. Binary Search Tree (`bst.h`)

A hierarchical data structure maintaining sorted order with logarithmic operations.

**Key Features:**

- Recursive tree operations
- Multiple traversal methods (inorder, preorder, postorder, level-order)
- Tree visualization and statistics
- Iterator support for tree traversal

### 5. HashMap (`hashmap.h`)

A hash table implementation with collision resolution via separate chaining.

**Key Features:**

- Separate chaining with std::list for collision resolution
- Dynamic resizing based on load factor
- Comprehensive statistics and debugging utilities
- Iterator support for key-value pairs

## 💡 Usage Examples

### Stack - Expression Evaluation

```cpp
DSLib::Stack<char> operators;
DSLib::Stack<double> operands;

// Convert infix to postfix notation
std::string infix = "3 + 4 * 2";
std::string postfix = infixToPostfix(infix, operators);

// Evaluate postfix expression
double result = evaluatePostfix(postfix, operands);
std::cout << "Result: " << result << std::endl;  // Output: 11
```

### Queue - Task Processing

```cpp
DSLib::Queue<std::string> taskQueue;

taskQueue.enqueue("Task 1");
taskQueue.enqueue("Task 2");
taskQueue.enqueue("Task 3");

while (!taskQueue.isEmpty()) {
    std::cout << "Processing: " << taskQueue.dequeue() << std::endl;
}
```

### LinkedList - Dynamic Data Management

```cpp
DSLib::LinkedList<int> list;

list.insertAtEnd(10);
list.insertAtEnd(20);
list.insertAtBeginning(5);
list.insertAtPosition(2, 15);

// Using STL-style iteration
for (const auto& value : list) {
    std::cout << value << " ";
}
// Output: 5 10 15 20
```

### BST - Sorted Data Storage

```cpp
DSLib::BST<std::string> dictionary;

dictionary.insert("apple");
dictionary.insert("banana");
dictionary.insert("cherry");

// Inorder traversal gives sorted output
dictionary.inorderTraversal([](const std::string& word) {
    std::cout << word << " ";
});
// Output: apple banana cherry
```

### HashMap - Key-Value Storage

```cpp
DSLib::HashMap<std::string, int> ages;

ages.put("Alice", 25);
ages.put("Bob", 30);
ages.put("Charlie", 35);

try {
    int aliceAge = ages.get("Alice");
    std::cout << "Alice is " << aliceAge << " years old" << std::endl;
} catch (const std::out_of_range& e) {
    std::cout << "Person not found" << std::endl;
}
```

## ⚡ Complexity Analysis

| Data Structure | Operation          | Average Case | Worst Case | Space Complexity |
| -------------- | ------------------ | ------------ | ---------- | ---------------- |
| **Stack**      | Push               | O(1)\*       | O(n)       | O(n)             |
|                | Pop                | O(1)         | O(1)       |                  |
|                | Peek               | O(1)         | O(1)       |                  |
| **Queue**      | Enqueue            | O(1)\*       | O(n)       | O(n)             |
|                | Dequeue            | O(1)         | O(1)       |                  |
|                | Front/Rear         | O(1)         | O(1)       |                  |
| **LinkedList** | Insert (Beginning) | O(1)         | O(1)       | O(n)             |
|                | Insert (End)       | O(n)         | O(n)       |                  |
|                | Insert (Position)  | O(n)         | O(n)       |                  |
|                | Delete             | O(n)         | O(n)       |                  |
|                | Search             | O(n)         | O(n)       |                  |
| **BST**        | Insert             | O(log n)     | O(n)       | O(n)             |
|                | Search             | O(log n)     | O(n)       |                  |
|                | Delete             | O(log n)     | O(n)       |                  |
|                | Traversal          | O(n)         | O(n)       |                  |
| **HashMap**    | Put                | O(1)         | O(n)       | O(n)             |
|                | Get                | O(1)         | O(n)       |                  |
|                | Remove             | O(1)         | O(n)       |                  |
|                | Resize             | O(n)         | O(n)       |                  |

\*Amortized constant time due to dynamic resizing

## 🎯 Demo Applications

The library includes three comprehensive demo applications:

### 1. Expression Evaluator

Demonstrates Stack usage for:

- Converting infix expressions to postfix notation
- Evaluating postfix expressions
- Step-by-step visualization of stack operations

### 2. Contact Manager

Showcases HashMap functionality with:

- Fast contact lookup and storage
- Case-insensitive search
- Dynamic resizing demonstration
- Collision handling visualization

### 3. Simple Dictionary

Illustrates BST capabilities through:

- Alphabetical word storage
- Prefix-based word search
- Tree structure visualization
- Sorted traversal operations

### Running the Demos

```bash
# Compile the demo application
g++ -std=c++11 -I. -o demo src/main.cpp

# Run the interactive demo
./demo
```

## 🔧 Building and Testing

### Prerequisites

- C++11 compatible compiler (GCC 4.9+, Clang 3.4+, MSVC 2015+)
- Standard C++ library

### Compilation Options

#### Using g++

```bash
# Basic compilation
g++ -std=c++11 -I. -o demo src/main.cpp

# With optimizations
g++ -std=c++11 -O2 -I. -o demo src/main.cpp

# Debug build
g++ -std=c++11 -g -DDEBUG -I. -o demo src/main.cpp
```

#### Using Makefile (Create your own)

```makefile
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I.
TARGET = demo
SOURCE = src/main.cpp

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

.PHONY: clean
```

### Testing

```bash
# Run all demo applications
./demo

# Select specific demos from the interactive menu:
# 1. Expression Evaluator (Stack Demo)
# 2. Contact Manager (HashMap Demo)
# 3. Simple Dictionary (BST Demo)
# 4. Basic Data Structure Operations
# 5. Run All Demos
```

## 📚 API Reference

### Common Operations

All data structures support these common operations where applicable:

- `size()` - Returns the number of elements
- `isEmpty()` - Checks if the structure is empty
- `clear()` - Removes all elements
- `display()` - Prints the contents to console

### Stack<T>

```cpp
void push(const T& value)           // Add element to top
T pop()                             // Remove and return top element
T peek() const                      // Return top element without removing
size_t getCapacity() const          // Get current capacity
```

### Queue<T>

```cpp
void enqueue(const T& value)        // Add element to rear
T dequeue()                         // Remove and return front element
T front() const                     // Return front element
T rear() const                      // Return rear element
Iterator begin()                    // STL-style iterator support
Iterator end()
```

### LinkedList<T>

```cpp
void insertAtBeginning(const T& value)    // Insert at start
void insertAtEnd(const T& value)          // Insert at end
void insertAtPosition(size_t pos, const T& value)  // Insert at position
bool deleteByValue(const T& value)        // Delete by value
bool deleteAtPosition(size_t pos)         // Delete at position
int search(const T& value) const          // Find element position
void forEach(std::function<void(const T&)> func)  // Apply function to all
```

### BST<T>

```cpp
void insert(const T& value)         // Insert value
bool search(const T& value) const   // Search for value
bool remove(const T& value)         // Remove value
T findMinimum() const               // Find minimum value
T findMaximum() const               // Find maximum value
int height() const                  // Get tree height
void inorderTraversal(std::function<void(const T&)> func)   // Inorder traversal
void preorderTraversal(std::function<void(const T&)> func)  // Preorder traversal
void postorderTraversal(std::function<void(const T&)> func) // Postorder traversal
void levelOrderTraversal(std::function<void(const T&)> func) // Level-order traversal
void printTree() const              // Visualize tree structure
```

### HashMap<K, V>

```cpp
void put(const K& key, const V& value)    // Insert/update key-value pair
V get(const K& key) const                 // Get value by key
bool remove(const K& key)                 // Remove key-value pair
bool containsKey(const K& key) const      // Check if key exists
std::vector<K> getKeys() const            // Get all keys
std::vector<V> getValues() const          // Get all values
void forEach(std::function<void(const K&, const V&)> func)  // Apply function to all pairs
size_t getBucketCount() const             // Get number of buckets
double getLoadFactor() const              // Get current load factor
void printBuckets() const                 // Debug: print bucket contents
```

## 🏗️ Architecture Design

### Template Design

All data structures are implemented as class templates, allowing them to work with any data type that supports:

- Copy constructor
- Assignment operator
- Comparison operators (where needed)

### Memory Management

- **RAII principles**: Automatic memory management through constructors and destructors
- **Exception safety**: Strong exception safety guarantee for most operations
- **Dynamic resizing**: Efficient geometric growth for dynamic structures

### Iterator Support

Several data structures provide STL-compatible iterators:

- **Queue**: Forward iterator for traversal
- **LinkedList**: Forward iterator with standard iterator interface
- **BST**: Iterator for tree traversal
- **HashMap**: Iterator for key-value pair traversal

## 🔍 Advanced Features

### Custom Hash Functions (HashMap)

```cpp
// Using custom hash function
DSLib::HashMap<CustomClass, int> map;
// Default hash function works for basic types
// Implement std::hash<CustomClass> for custom types
```

### Function Objects and Lambdas

```cpp
// Using lambdas with forEach
list.forEach([](const int& value) {
    std::cout << value * 2 << " ";
});

// Using with BST traversals
bst.inorderTraversal([&results](const std::string& value) {
    results.push_back(value);
});
```

### Memory Efficiency

- Stack and Queue use geometric growth (typically 2x) for amortized O(1) insertions
- HashMap automatically resizes when load factor exceeds 0.75
- LinkedList uses only necessary memory with node-based allocation
- BST memory usage scales linearly with number of elements

## 🤝 Contributing

We welcome contributions to DS-Lib! Here's how you can help:

1. **Fork the repository**
2. **Create a feature branch**: `git checkout -b feature/amazing-feature`
3. **Commit your changes**: `git commit -m 'Add amazing feature'`
4. **Push to the branch**: `git push origin feature/amazing-feature`
5. **Open a Pull Request**

### Contribution Guidelines

- Follow the existing code style and conventions
- Add comprehensive tests for new features
- Update documentation for API changes
- Ensure backward compatibility when possible
- Add examples for new functionality

### Development Setup

```bash
git clone https://github.com/yourusername/DS-Lib.git
cd DS-Lib
g++ -std=c++11 -g -DDEBUG -I. -o test_demo src/main.cpp
./test_demo
```

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2024 DS-Lib Contributors

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## 🙏 Acknowledgments

- Inspired by the C++ Standard Template Library (STL)
- Thanks to the C++ community for best practices and design patterns
- Educational resources from various computer science textbooks and courses

## 📧 Contact

- **GitHub**: [yourusername](https://github.com/yourusername)
- **Email**: your.email@example.com
- **Issues**: [GitHub Issues](https://github.com/yourusername/DS-Lib/issues)

## 🔄 Version History

- **v1.0.0** (Current) - Initial release with all five core data structures
  - Stack with dynamic array implementation
  - Queue with circular array and iterators
  - LinkedList with comprehensive operations
  - BST with multiple traversal methods
  - HashMap with separate chaining and dynamic resizing
  - Comprehensive demo applications
  - Full documentation and examples

---

**Happy Coding with DS-Lib! 🚀**

_A modern, efficient, and educational approach to fundamental data structures in C++._
