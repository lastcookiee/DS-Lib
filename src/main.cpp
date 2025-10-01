#include <iostream>
#include <string>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <cmath>
#include <iomanip>

// Include all DS-Lib headers
#include "../include/stack.h"
#include "../include/queue.h"
#include "../include/linked_list.h"
#include "../include/bst.h"
#include "../include/hashmap.h"

using namespace DSLib;
using namespace std;

/**
 * DS-Lib Demo Application
 * Demonstrates the usage of all data structures with practical examples:
 * 1. Expression Evaluator using Stack
 * 2. Contact Manager using HashMap
 * 3. Simple Dictionary using BST
 */

// ======================== UTILITY FUNCTIONS ========================

void printSeparator(const string &title = "")
{
    cout << "\n"
         << string(60, '=') << endl;
    if (!title.empty())
    {
        cout << "  " << title << endl;
        cout << string(60, '=') << endl;
    }
}

void printHeader(const string &title)
{
    cout << "\n"
         << string(60, '*') << endl;
    cout << "*" << string(58, ' ') << "*" << endl;
    cout << "*" << string((58 - title.length()) / 2, ' ') << title
         << string((58 - title.length() + 1) / 2, ' ') << "*" << endl;
    cout << "*" << string(58, ' ') << "*" << endl;
    cout << string(60, '*') << endl;
}

// ======================== EXPRESSION EVALUATOR DEMO ========================

class ExpressionEvaluator
{
private:
    /**
     * @brief Get precedence of operators
     */
    static int precedence(char op)
    {
        switch (op)
        {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
        }
    }

    /**
     * @brief Check if character is an operator
     */
    static bool isOperator(char c)
    {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
    }

    /**
     * @brief Perform arithmetic operation
     */
    static double performOperation(double a, double b, char op)
    {
        switch (op)
        {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            if (b == 0)
                throw runtime_error("Division by zero");
            return a / b;
        case '^':
            return pow(a, b);
        default:
            throw runtime_error("Invalid operator");
        }
    }

public:
    /**
     * @brief Convert infix expression to postfix using Stack
     */
    static string infixToPostfix(const string &infix)
    {
        Stack<char> operatorStack;
        stringstream postfix;

        cout << "\nStep-by-step conversion of \"" << infix << "\" to postfix:" << endl;
        cout << string(50, '-') << endl;

        for (size_t i = 0; i < infix.length(); ++i)
        {
            char c = infix[i];

            if (isspace(c))
                continue;

            cout << "Processing '" << c << "': ";

            if (isalnum(c))
            {
                // Operand - add to output
                postfix << c << " ";
                cout << "Added to output" << endl;
            }
            else if (c == '(')
            {
                // Left parenthesis - push to stack
                operatorStack.push(c);
                cout << "Pushed to stack" << endl;
            }
            else if (c == ')')
            {
                // Right parenthesis - pop until left parenthesis
                cout << "Pop until '(': ";
                while (!operatorStack.isEmpty() && operatorStack.peek() != '(')
                {
                    postfix << operatorStack.pop() << " ";
                }
                if (!operatorStack.isEmpty())
                {
                    operatorStack.pop(); // Remove the '('
                }
                cout << "Done" << endl;
            }
            else if (isOperator(c))
            {
                // Operator - pop operators with higher or equal precedence
                cout << "Pop higher/equal precedence: ";
                while (!operatorStack.isEmpty() &&
                       operatorStack.peek() != '(' &&
                       precedence(operatorStack.peek()) >= precedence(c))
                {
                    postfix << operatorStack.pop() << " ";
                }
                operatorStack.push(c);
                cout << "Then pushed '" << c << "'" << endl;
            }

            cout << "  Stack: ";
            operatorStack.display();
            cout << "  Output: " << postfix.str() << endl;
            cout << endl;
        }

        // Pop remaining operators
        cout << "Final step - Pop remaining operators:" << endl;
        while (!operatorStack.isEmpty())
        {
            postfix << operatorStack.pop() << " ";
        }

        return postfix.str();
    }

    /**
     * @brief Evaluate postfix expression using Stack
     */
    static double evaluatePostfix(const string &postfix)
    {
        Stack<double> operandStack;
        stringstream ss(postfix);
        string token;

        cout << "\nEvaluating postfix expression: " << postfix << endl;
        cout << string(50, '-') << endl;

        while (ss >> token)
        {
            cout << "Processing '" << token << "': ";

            if (token.length() == 1 && isOperator(token[0]))
            {
                // Operator - pop two operands and perform operation
                if (operandStack.size() < 2)
                {
                    throw runtime_error("Invalid expression");
                }

                double b = operandStack.pop();
                double a = operandStack.pop();
                double result = performOperation(a, b, token[0]);

                operandStack.push(result);
                cout << a << " " << token[0] << " " << b << " = " << result << endl;
            }
            else
            {
                // Operand - push to stack
                double value = stod(token);
                operandStack.push(value);
                cout << "Pushed " << value << endl;
            }

            cout << "  Stack: ";
            operandStack.display();
            cout << endl;
        }

        if (operandStack.size() != 1)
        {
            throw runtime_error("Invalid expression");
        }

        return operandStack.pop();
    }
};

void demonstrateExpressionEvaluator()
{
    printHeader("EXPRESSION EVALUATOR DEMO");
    cout << "Using Stack data structure to convert infix to postfix and evaluate expressions" << endl;

    vector<string> expressions = {
        "3 + 4 * 2",
        "( 3 + 4 ) * 2",
        "3 + 4 * 2 / ( 1 - 5 ) ^ 2",
        "2 ^ 3 + 1"};

    for (const auto &expr : expressions)
    {
        printSeparator("Expression: " + expr);

        try
        {
            string postfix = ExpressionEvaluator::infixToPostfix(expr);
            cout << "\nPostfix: " << postfix << endl;

            double result = ExpressionEvaluator::evaluatePostfix(postfix);
            cout << "\nFinal Result: " << result << endl;
        }
        catch (const exception &e)
        {
            cout << "Error: " << e.what() << endl;
        }
    }
}

// ======================== CONTACT MANAGER DEMO ========================

struct Contact
{
    string name;
    string phone;
    string email;

    Contact() = default;
    Contact(const string &n, const string &p, const string &e)
        : name(n), phone(p), email(e) {}

    friend ostream &operator<<(ostream &os, const Contact &contact)
    {
        os << contact.name << " (Phone: " << contact.phone << ", Email: " << contact.email << ")";
        return os;
    }
};

class ContactManager
{
private:
    HashMap<string, Contact> contacts;

public:
    void addContact(const string &name, const string &phone, const string &email)
    {
        string key = name;
        transform(key.begin(), key.end(), key.begin(), ::tolower);
        contacts.put(key, Contact(name, phone, email));
        cout << "Added contact: " << name << endl;
    }

    void findContact(const string &name)
    {
        string key = name;
        transform(key.begin(), key.end(), key.begin(), ::tolower);

        try
        {
            Contact contact = contacts.get(key);
            cout << "Found: " << contact << endl;
        }
        catch (const out_of_range &)
        {
            cout << "Contact '" << name << "' not found" << endl;
        }
    }

    void updateContact(const string &name, const string &phone, const string &email)
    {
        string key = name;
        transform(key.begin(), key.end(), key.begin(), ::tolower);

        if (contacts.containsKey(key))
        {
            contacts.put(key, Contact(name, phone, email));
            cout << "Updated contact: " << name << endl;
        }
        else
        {
            cout << "Contact '" << name << "' not found" << endl;
        }
    }

    void removeContact(const string &name)
    {
        string key = name;
        transform(key.begin(), key.end(), key.begin(), ::tolower);

        if (contacts.remove(key))
        {
            cout << "Removed contact: " << name << endl;
        }
        else
        {
            cout << "Contact '" << name << "' not found" << endl;
        }
    }

    void listAllContacts()
    {
        cout << "\nAll Contacts:" << endl;
        cout << string(40, '-') << endl;

        if (contacts.isEmpty())
        {
            cout << "No contacts found" << endl;
        }
        else
        {
            contacts.forEach([](const string & /* key */, const Contact &contact)
                             { cout << "- " << contact << endl; });
        }

        cout << "\nTotal contacts: " << contacts.size() << endl;
        cout << "HashMap stats - Buckets: " << contacts.getBucketCount()
             << ", Load factor: " << fixed << setprecision(2) << contacts.getLoadFactor() << endl;
    }

    void searchByPartialName(const string &partial)
    {
        cout << "\nSearching for contacts containing '" << partial << "':" << endl;
        cout << string(40, '-') << endl;

        string searchTerm = partial;
        transform(searchTerm.begin(), searchTerm.end(), searchTerm.begin(), ::tolower);

        bool found = false;
        contacts.forEach([&](const string &key, const Contact &contact)
                         {
            if (key.find(searchTerm) != string::npos) {
                cout << "- " << contact << endl;
                found = true;
            } });

        if (!found)
        {
            cout << "No contacts found containing '" << partial << "'" << endl;
        }
    }
};

void demonstrateContactManager()
{
    printHeader("CONTACT MANAGER DEMO");
    cout << "Using HashMap data structure to manage contacts with fast O(1) lookup" << endl;

    ContactManager manager;

    printSeparator("Adding Contacts");
    manager.addContact("John Doe", "555-1234", "john@email.com");
    manager.addContact("Jane Smith", "555-5678", "jane@email.com");
    manager.addContact("Bob Johnson", "555-9012", "bob@email.com");
    manager.addContact("Alice Brown", "555-3456", "alice@email.com");
    manager.addContact("Charlie Wilson", "555-7890", "charlie@email.com");

    manager.listAllContacts();

    printSeparator("Finding Contacts");
    manager.findContact("John Doe");
    manager.findContact("jane smith"); // Case insensitive
    manager.findContact("Unknown Person");

    printSeparator("Updating Contact");
    manager.updateContact("John Doe", "555-1111", "john.doe@newemail.com");
    manager.findContact("John Doe");

    printSeparator("Partial Name Search");
    manager.searchByPartialName("john");
    manager.searchByPartialName("son");

    printSeparator("Removing Contact");
    manager.removeContact("Bob Johnson");
    manager.listAllContacts();
}

// ======================== SIMPLE DICTIONARY DEMO ========================

class SimpleDictionary
{
private:
    BST<string> words;

public:
    void addWord(const string &word)
    {
        string lowercaseWord = word;
        transform(lowercaseWord.begin(), lowercaseWord.end(), lowercaseWord.begin(), ::tolower);

        if (words.search(lowercaseWord))
        {
            cout << "Word '" << word << "' already exists in dictionary" << endl;
        }
        else
        {
            words.insert(lowercaseWord);
            cout << "Added '" << word << "' to dictionary" << endl;
        }
    }

    void searchWord(const string &word)
    {
        string lowercaseWord = word;
        transform(lowercaseWord.begin(), lowercaseWord.end(), lowercaseWord.begin(), ::tolower);

        if (words.search(lowercaseWord))
        {
            cout << "✓ '" << word << "' found in dictionary" << endl;
        }
        else
        {
            cout << "✗ '" << word << "' not found in dictionary" << endl;
        }
    }

    void removeWord(const string &word)
    {
        string lowercaseWord = word;
        transform(lowercaseWord.begin(), lowercaseWord.end(), lowercaseWord.begin(), ::tolower);

        if (words.remove(lowercaseWord))
        {
            cout << "Removed '" << word << "' from dictionary" << endl;
        }
        else
        {
            cout << "Word '" << word << "' not found in dictionary" << endl;
        }
    }

    void displayStatistics()
    {
        cout << "\nDictionary Statistics:" << endl;
        cout << string(30, '-') << endl;
        cout << "Total words: " << words.size() << endl;
        cout << "Tree height: " << words.height() << endl;

        if (!words.isEmpty())
        {
            cout << "Alphabetically first word: " << words.findMinimum() << endl;
            cout << "Alphabetically last word: " << words.findMaximum() << endl;
        }
    }

    void displayAllWords()
    {
        cout << "\nAll words in alphabetical order (BST inorder traversal):" << endl;
        cout << string(50, '-') << endl;

        if (words.isEmpty())
        {
            cout << "Dictionary is empty" << endl;
        }
        else
        {
            int count = 0;
            words.inorderTraversal([&count](const string &word)
                                   { cout << ++count << ". " << word << endl; });
        }
    }

    void displayTreeStructure()
    {
        cout << "\nBinary Search Tree structure:" << endl;
        cout << string(40, '-') << endl;
        words.printTree();
    }

    void findWordsWithPrefix(const string &prefix)
    {
        cout << "\nWords starting with '" << prefix << "':" << endl;
        cout << string(30, '-') << endl;

        string lowercasePrefix = prefix;
        transform(lowercasePrefix.begin(), lowercasePrefix.end(), lowercasePrefix.begin(), ::tolower);

        bool found = false;
        words.inorderTraversal([&](const string &word)
                               {
            if (word.substr(0, lowercasePrefix.length()) == lowercasePrefix) {
                cout << "- " << word << endl;
                found = true;
            } });

        if (!found)
        {
            cout << "No words found with prefix '" << prefix << "'" << endl;
        }
    }
};

void demonstrateSimpleDictionary()
{
    printHeader("SIMPLE DICTIONARY DEMO");
    cout << "Using Binary Search Tree (BST) to maintain sorted dictionary with O(log n) operations" << endl;

    SimpleDictionary dictionary;

    printSeparator("Adding Words");
    vector<string> wordsToAdd = {
        "apple", "banana", "cherry", "date", "elderberry",
        "fig", "grape", "honeydew", "kiwi", "lemon",
        "mango", "orange", "papaya", "quince", "raspberry"};

    // Add words in random order to show BST balancing
    vector<string> randomOrder = {"mango", "apple", "quince", "cherry", "orange",
                                  "banana", "raspberry", "fig", "lemon", "kiwi",
                                  "elderberry", "papaya", "grape", "date", "honeydew"};

    for (const auto &word : randomOrder)
    {
        dictionary.addWord(word);
    }

    dictionary.displayStatistics();
    dictionary.displayAllWords();

    printSeparator("Searching Words");
    dictionary.searchWord("apple");
    dictionary.searchWord("BANANA"); // Case insensitive
    dictionary.searchWord("watermelon");
    dictionary.searchWord("grape");

    printSeparator("Tree Structure Visualization");
    dictionary.displayTreeStructure();

    printSeparator("Prefix Search");
    dictionary.findWordsWithPrefix("a");
    dictionary.findWordsWithPrefix("gr");
    dictionary.findWordsWithPrefix("z");

    printSeparator("Removing Words");
    dictionary.removeWord("banana");
    dictionary.removeWord("mango");
    dictionary.removeWord("unknown");

    dictionary.displayStatistics();
    dictionary.displayAllWords();
}

// ======================== COMPREHENSIVE DATA STRUCTURE TESTS ========================

void demonstrateBasicOperations()
{
    printHeader("BASIC DATA STRUCTURE OPERATIONS");

    printSeparator("Stack Demo");
    Stack<int> stack;
    cout << "Pushing: 10, 20, 30" << endl;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    stack.display();

    cout << "Peek: " << stack.peek() << endl;
    cout << "Pop: " << stack.pop() << endl;
    stack.display();

    printSeparator("Queue Demo");
    Queue<string> queue;
    cout << "Enqueuing: \"First\", \"Second\", \"Third\"" << endl;
    queue.enqueue("First");
    queue.enqueue("Second");
    queue.enqueue("Third");
    queue.display();

    cout << "Front: " << queue.front() << endl;
    cout << "Dequeue: " << queue.dequeue() << endl;
    queue.display();

    printSeparator("LinkedList Demo");
    LinkedList<int> list;
    cout << "Inserting at end: 1, 2, 3" << endl;
    list.insertAtEnd(1);
    list.insertAtEnd(2);
    list.insertAtEnd(3);
    list.display();

    cout << "Inserting at beginning: 0" << endl;
    list.insertAtBeginning(0);
    list.display();

    cout << "Inserting at position 2: 99" << endl;
    list.insertAtPosition(2, 99);
    list.display();

    cout << "Searching for 99: Position " << list.search(99) << endl;
    cout << "Deleting value 99" << endl;
    list.deleteByValue(99);
    list.display();
}

// ======================== MAIN FUNCTION ========================

void showMenu()
{
    cout << "\n"
         << string(60, '=') << endl;
    cout << "           DS-Lib Demo Application Menu" << endl;
    cout << string(60, '=') << endl;
    cout << "1. Expression Evaluator (Stack Demo)" << endl;
    cout << "2. Contact Manager (HashMap Demo)" << endl;
    cout << "3. Simple Dictionary (BST Demo)" << endl;
    cout << "4. Basic Data Structure Operations" << endl;
    cout << "5. Run All Demos" << endl;
    cout << "6. Exit" << endl;
    cout << string(60, '=') << endl;
    cout << "Enter your choice (1-6): ";
}

int main()
{
    cout << string(60, '*') << endl;
    cout << "*" << string(58, ' ') << "*" << endl;
    cout << "*" << string(15, ' ') << "DS-Lib Demo Application" << string(15, ' ') << "*" << endl;
    cout << "*" << string(10, ' ') << "Custom Data Structure Library in C++" << string(10, ' ') << "*" << endl;
    cout << "*" << string(58, ' ') << "*" << endl;
    cout << string(60, '*') << endl;

    cout << "\nWelcome to DS-Lib demonstration!" << endl;
    cout << "This application showcases the usage of our custom data structure library:" << endl;
    cout << "• Stack - LIFO data structure" << endl;
    cout << "• Queue - FIFO data structure" << endl;
    cout << "• LinkedList - Dynamic linear data structure" << endl;
    cout << "• BST - Binary Search Tree for sorted data" << endl;
    cout << "• HashMap - Hash table for key-value storage" << endl;

    int choice;
    do
    {
        showMenu();
        cin >> choice;

        // Check if input failed (EOF or invalid input)
        if (cin.fail() || cin.eof())
        {
            cout << "\nInput ended. Exiting demo." << endl;
            break;
        }

        cin.ignore(); // Clear input buffer

        try
        {
            switch (choice)
            {
            case 1:
                demonstrateExpressionEvaluator();
                break;
            case 2:
                demonstrateContactManager();
                break;
            case 3:
                demonstrateSimpleDictionary();
                break;
            case 4:
                demonstrateBasicOperations();
                break;
            case 5:
                demonstrateBasicOperations();
                demonstrateExpressionEvaluator();
                demonstrateContactManager();
                demonstrateSimpleDictionary();
                break;
            case 6:
                cout << "\nThank you for using DS-Lib Demo Application!" << endl;
                cout << "Goodbye! 👋" << endl;
                break;
            default:
                cout << "Invalid choice! Please enter a number between 1 and 6." << endl;
            }

            if (choice != 6)
            {
                cout << "\nPress Enter to continue...";
                if (!cin.eof())
                {
                    cin.get();
                }
            }
        }
        catch (const exception &e)
        {
            cout << "Error: " << e.what() << endl;
            cout << "Press Enter to continue...";
            cin.get();
        }

    } while (choice != 6);

    return 0;
}