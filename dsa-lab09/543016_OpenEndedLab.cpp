/*
 Name: Shaheer Hasan Khan
 Registration No: 543016
 Section: BSCS-15D

 Design:
 Students are stored in a binary search tree (BST). Roll
 numbers are unique and we mostly search by roll number, so a BST makes
 searching quick, and an in-order walk shows students sorted by roll number in ascending
 order for free. It also grows as needed, so there is no running out of predefine size
 problem like with an array.

 Help requests are stored in a queue (the library std::queue was used) because the desk
 should serve whoever asked first. The same student can ask more than once, so
 repeats are allowed, but only registered roll numbers are accepted.

 The menu lets the user add a student, search by roll number, display all
 students, add a help request, serve the next request, and exit. Duplicate
 roll numbers are rejected, a failed search shows a clear message, empty cases
 are handled, and the tree is freed before the program exits.

 Time complexity (n = number of students, h = height of the tree):
 Adding and searching a student both take O(h), which is O(n) in the worst
 case. That happens when roll numbers are added in sorted order and the tree
 turns into a chain. On a balanced tree it would be O(log n).
 Displaying all students is O(n). Adding and serving a request are O(1), apart
 from the O(h) check that the student exists.

 NOTE: BST gives O(log n) on average for an arbitrary arrival order like lets say
 roll number 50 is the first insertion then 30 then 60 so we get a balanced tree. However,
 if insertion at the very first node and arrival or nodes are all in ASCENDING order then
 we will get a skewed tree and we get worst case which is O(n) and can get a better result
 using arrays with the 0(1) address calculation method but the condition for arrays to be better
 is that the arrival or roll numbers is STRICTLY in ascending order. Otherwise sorting in arrays requires
 checking each entry which will be O(n).

 Testing: empty display and empty serve, five students (50, 30, 70, 20, 40),
 a duplicate roll number (30), searching for 40 (found) and 99 (missing), a
 request for unregistered roll number 99 (rejected), requests for 40, 20, 40
 served in the same order, and serving again on an empty queue.

 Sources: Written by me using my class notes, mids preperation and google search. 
*/

#include <iostream>
#include <queue>
#include <string>
using namespace std;

// One student record, which is also a node of the BST.
struct Student {
    int rollNo;
    string name;
    Student *left = NULL;
    Student *right = NULL;

    Student(int r, const string &n) : rollNo(r), name(n) {}
};

// Returns the student with this roll number, or NULL if not found.
Student *searchStudent(Student *root, int rollNo) {
    while (root != NULL && root->rollNo != rollNo)
        root = (rollNo < root->rollNo) ? root->left : root->right;
    return root;
}

// Adds a student. Returns false if the roll number is already taken.
bool addStudent(Student *&root, int rollNo, const string &name) {
    if (root == NULL) {     // First entry duh
        root = new Student(rollNo, name);
        return true;
    }
    if (rollNo == root->rollNo) return false;   // duplicate m8
    return addStudent(rollNo < root->rollNo ? root->left : root->right, rollNo, name);
}

// Prints students in order of roll number (left, node, right) INORDER traversal.
void displayStudents(Student *root) {
    if (root == NULL) return;
    displayStudents(root->left);
    cout << "  " << root->rollNo << " - " << root->name << endl;
    displayStudents(root->right);
}

// Deletes every node, children first and then the parent.
void freeStudents(Student *root) {
    if (root == NULL) return;
    freeStudents(root->left);
    freeStudents(root->right);
    delete root;
}

int main() {
    Student *root = NULL;
    queue<int> requests;   // roll numbers waiting for help, earliest at the front
    int choice, rollNo;
    string name;

    do {
        cout << "\nStudent Help Desk" << endl;
        cout << "1. Add student\n2. Search by roll number\n3. Display all students\n"
             << "4. Add help request\n5. Serve next help request\n0. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Roll number: ";
            cin >> rollNo;
            cout << "Name: ";
            cin >> ws;
            getline(cin, name);     // Used getline as it reads spaces for names and 
            if (addStudent(root, rollNo, name))
                cout << "Student added." << endl;
            else
                cout << "Roll number " << rollNo << " already exists. Not added." << endl;
        }
        else if (choice == 2) {
            cout << "Roll number to search: ";
            cin >> rollNo;
            Student *s = searchStudent(root, rollNo);
            if (s != NULL)
                cout << "Found: " << s->rollNo << " - " << s->name << endl;
            else
                cout << "No student with roll number " << rollNo << "." << endl;
        }
        else if (choice == 3) {
            if (root == NULL)
                cout << "No students registered yet." << endl;
            else
                displayStudents(root);
        }
        else if (choice == 4) {
            cout << "Roll number asking for help: ";
            cin >> rollNo;
            if (searchStudent(root, rollNo) == NULL) {
                cout << "Request rejected: roll number " << rollNo << " is not registered." << endl;
            } else {
                requests.push(rollNo);
                cout << "Request added to the queue." << endl;
            }
        }
        else if (choice == 5) {
            if (requests.empty()) {
                cout << "No requests to serve." << endl;
            } else {
                // The student always exists because requests are checked when added.
                Student *s = searchStudent(root, requests.front());
                requests.pop();
                cout << "Now serving: " << s->rollNo << " - " << s->name << endl;
            }
        }
        else if (choice != 0) {
            cout << "Invalid option, try again." << endl;
        }
    } while (choice != 0);

    freeStudents(root);   // the queue cleans itself up
    return 0;
}