#include<iostream>
using namespace std;

/*
    Priority Queue using Sorted Linked List
    Rule followed:
    1. Higher priority element comes first
    2. If priority is same, larger data value comes first
    3. Deletion removes the element at the head (O(1))
*/

struct Node {
    int data;       // value stored in queue
    int priority;   // priority of element
    Node* next;     // pointer to next node
};

class PriorityQueue {
    Node* head;     // pointer to first element (highest priority)

public:
    // Constructor: initialize empty queue
    PriorityQueue() {
        head = NULL;
    }

    /*
        INSERT FUNCTION
        Maintains the linked list in sorted order:
        Highest priority at the beginning
    */
    void insert(int value, int pr) {

        // Create new node
        Node* newNode = new Node{value, pr, NULL};

        /*
            Case 1:
            Insert at beginning if:
            - Queue is empty
            - New priority is greater than head priority
            - Priority same but data greater (tie-breaking rule)
        */
        if (head == NULL || 
            pr > head->priority ||
            (pr == head->priority && value > head->data)) {

            newNode->next = head;  // link new node to current head
            head = newNode;        // update head
        }
        else {
            /*
                Case 2:
                Find correct position in list
                Traverse while next node should stay ahead
            */
            Node* temp = head;

            while (temp->next != NULL &&
                  (temp->next->priority > pr ||
                  (temp->next->priority == pr && temp->next->data > value))) {
                temp = temp->next;
            }

            // Insert new node in correct position
            newNode->next = temp->next;
            temp->next = newNode;
        }

        cout << "Inserted: " << value << "(" << pr << ")\n";
    }

    /*
        DELETE FUNCTION
        Since list is sorted, highest priority is always at head
        Time Complexity: O(1)
    */
    void deleteHighestPriority() {

        // Underflow condition
        if (head == NULL) {
            cout << "Queue underflow\n";
            return;
        }

        Node* temp = head;

        cout << "Deleted: " << temp->data << "(" << temp->priority << ")\n";

        head = head->next;  // move head forward
        delete temp;        // free memory
    }

    /*
        DISPLAY FUNCTION
        Prints elements from highest to lowest priority
    */
    void display() {
        if (head == NULL) {
            cout << "Queue is empty\n";
            return;
        }

        Node* temp = head;

        cout << "\nPriority Queue Elements (Data(Priority)):\n";

        while (temp != NULL) {
            cout << temp->data << "(" << temp->priority << ")\n";
            temp = temp->next;
        }
    }
};

int main() {

    PriorityQueue pq;

    // Test deletion on empty queue
    pq.deleteHighestPriority();
    pq.display();

    // Insert elements
    pq.insert(12,1);
    pq.insert(12,8);
    pq.insert(10,8);
    pq.insert(11,8);
    pq.insert(18,3);
    pq.insert(14,9);
    pq.insert(38,1);

    // Display queue
    pq.display();

    // Delete highest priority element
    pq.deleteHighestPriority();

    // Display after deletion
    pq.display();

    return 0;
}
