#include<iostream>
using namespace std;

/*
    Priority Queue using Linked List (Unsorted)

    Approach:
    - Insertion: Insert at the end of the list (O(1) or O(n) due to traversal)
    - Deletion: Find highest priority element by traversal (O(n))

    Rule:
    - Element with highest priority is deleted first
*/

 // Node structure representing one element of the queue
struct Node {
    int data;       // value stored
    int priority;   // priority of the element
    Node* next;     // pointer to next node
};

class PriorityQueue {
    Node* head;     // pointer to first node of the list

public:
    // Constructor: initialize empty queue
    PriorityQueue() {
        head = NULL;
    }

    /*
        INSERT FUNCTION
        Inserts element at the end of the linked list.
        No sorting is maintained here.
    */
    void insert(int value, int pr) {

        // Create new node
        Node* newNode = new Node{value, pr, NULL};

        // If queue is empty, new node becomes head
        if(head == NULL) {
            head = newNode;
        } 
        else {
            // Traverse to last node
            Node* temp = head;
            while(temp->next != NULL) {
                temp = temp->next;
            }

            // Attach new node at the end
            temp->next = newNode;
        }

        cout << "Inserted: " << value << "(" << pr << ")\n";
    }

    /*
        DELETE FUNCTION
        Finds and removes the node with highest priority.
        Requires full traversal of list.
    */
    void deleteHighestPriority() {

        // Underflow condition
        if(head == NULL) {
            cout << "Queue underflow\n";
            return;
        }
        
        Node* temp = head;
        Node* highest = head;        // pointer to highest priority node
        Node* prev = NULL;           // tracks previous node during traversal
        Node* prevHighest = NULL;    // tracks previous node of highest

        // Traverse list to find highest priority node
        while (temp != NULL) {

            if(temp->priority > highest->priority) {
                highest = temp;
                prevHighest = prev;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Deleted: " << highest->data << "(" << highest->priority << ")\n";

        // Remove highest priority node
        if(prevHighest == NULL) {
            // Highest node is the first node
            head = highest->next;
        } 
        else {
            // Highest node is in middle or end
            prevHighest->next = highest->next;
        }

        // Free memory
        delete highest;
    }

    /*
        DISPLAY FUNCTION
        Prints all elements of the queue
    */
    void display() {

        if(head == NULL) {
            cout << "Queue is empty\n";
            return;
        }

        Node* temp = head;

        cout << "\nPriority Queue Elements (Data(Priority)):\n";

        while(temp != NULL) {
            cout << temp->data << "(" << temp->priority << ")\n";
            temp = temp->next;
        }
    }
};

int main() {

    PriorityQueue pq;

    // Display empty queue
    pq.display();

    // Insert elements
    pq.insert(2,1);
    pq.insert(12,3);
    pq.insert(10,8);
    pq.insert(14,5);

    // Display queue
    pq.display();

    // Delete highest priority element
    pq.deleteHighestPriority();

    // Display after deletion
    pq.display();

    return 0;
}
