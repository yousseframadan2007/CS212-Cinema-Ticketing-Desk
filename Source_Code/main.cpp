#include <iostream>
#include <string>

using namespace std;

struct Screening {
    int id;
    string movie;
    string time;
    int seats;
    int price;
    Screening* next;
};

struct Request {
    string customer;
    int screeningId;
    int tickets;
    Request* next;
};

struct Booking {
    int code;
    string customer;
    int screeningId;
    string movie;
    int tickets;
    Booking* left;
    Booking* right;
};

struct Refund {
    int code;
    string customer;
    int screeningId;
    string movie;
    int tickets;
    Refund* next;
};

Screening* head = NULL;
int screeningCount = 0;
Request* qFront = NULL;
Request* qRear = NULL;
int queueCount = 0;
Booking* root = NULL;
int bookingCount = 0;
Refund* stackTop = NULL;
int refundCount = 0;
int nextCode = 1001;

int readInt(string message) {
    int x;
    cout << message;
    while (!(cin >> x)) {
        cout << "Invalid number, try again: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(1000, '\n');
    return x;
}

Screening* findScreening(int id) {
    Screening* cur = head;
    while (cur != NULL) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

bool addScreening(int id, string movie, string time, int seats, int price) {
    if (findScreening(id) != NULL) return false;

    Screening* n = new Screening;
    n->id = id;
    n->movie = movie;
    n->time = time;
    n->seats = seats;
    n->price = price;
    n->next = NULL;

    if (head == NULL) {
        head = n;
    } else {
        Screening* cur = head;
        while (cur->next != NULL) cur = cur->next;
        cur->next = n;
    }
    screeningCount++;
    return true;
}

bool deleteScreening(int id) {
    if (head == NULL) return false;

    if (head->id == id) {
        Screening* temp = head;
        head = head->next;
        delete temp;
        screeningCount--;
        return true;
    }

    Screening* prev = head;
    while (prev->next != NULL && prev->next->id != id) prev = prev->next;
    if (prev->next == NULL) return false;

    Screening* temp = prev->next;
    prev->next = temp->next;
    delete temp;
    screeningCount--;
    return true;
}

void showScreenings() {
    if (head == NULL) {
        cout << "No screenings.\n";
        return;
    }
    Screening* cur = head;
    while (cur != NULL) {
        cout << "ID: " << cur->id << " | " << cur->movie << " | " << cur->time
             << " | Seats: " << cur->seats << " | Price: " << cur->price << "\n";
        cur = cur->next;
    }
}

void sortScreenings() {
    if (head == NULL || head->next == NULL) {
        cout << "Nothing to sort (0 or 1 screening).\n";
        return;
    }
    Screening* sorted = NULL;
    Screening* cur = head;
    while (cur != NULL) {
        Screening* nextNode = cur->next;
        if (sorted == NULL || cur->id < sorted->id) {
            cur->next = sorted;
            sorted = cur;
        } else {
            Screening* t = sorted;
            while (t->next != NULL && t->next->id < cur->id) t = t->next;
            cur->next = t->next;
            t->next = cur;
        }
        cur = nextNode;
    }
    head = sorted;
    cout << "Sorted by ID (Insertion Sort):\n";
    showScreenings();
}

bool isQueueEmpty() { return qFront == NULL; }
int queueSize() { return queueCount; }
Request* frontRequest() { return qFront; }

void enqueue(string customer, int screeningId, int tickets) {
    Request* n = new Request;
    n->customer = customer;
    n->screeningId = screeningId;
    n->tickets = tickets;
    n->next = NULL;
    if (qRear == NULL) {
        qFront = qRear = n;
    } else {
        qRear->next = n;
        qRear = n;
    }
    queueCount++;
}

bool dequeue(Request& out) {
    if (isQueueEmpty()) return false;
    Request* temp = qFront;
    out = *temp;
    qFront = qFront->next;
    if (qFront == NULL) qRear = NULL;
    delete temp;
    queueCount--;
    return true;
}

void showQueue() {
    if (isQueueEmpty()) {
        cout << "No pending requests.\n";
        return;
    }
    Request* cur = qFront;
    while (cur != NULL) {
        cout << cur->customer << " | Screening: " << cur->screeningId
             << " | Tickets: " << cur->tickets << "\n";
        cur = cur->next;
    }
}

bool hasRequestFor(int screeningId) {
    Request* cur = qFront;
    while (cur != NULL) {
        if (cur->screeningId == screeningId) return true;
        cur = cur->next;
    }
    return false;
}

bool isBSTEmpty() { return root == NULL; }
int bstSize() { return bookingCount; }

Booking* insertBST(Booking* node, int code, string customer, int sId, string movie, int tickets, bool& ok) {
    if (node == NULL) {
        Booking* n = new Booking;
        n->code = code;
        n->customer = customer;
        n->screeningId = sId;
        n->movie = movie;
        n->tickets = tickets;
        n->left = NULL;
        n->right = NULL;
        ok = true;
        bookingCount++;
        return n;
    }
    if (code < node->code) node->left = insertBST(node->left, code, customer, sId, movie, tickets, ok);
    else if (code > node->code) node->right = insertBST(node->right, code, customer, sId, movie, tickets, ok);
    else ok = false;
    return node;
}

Booking* searchBST(Booking* node, int code) {
    if (node == NULL || node->code == code) return node;
    if (code < node->code) return searchBST(node->left, code);
    return searchBST(node->right, code);
}

Booking* minNode(Booking* node) {
    while (node->left != NULL) node = node->left;
    return node;
}

Booking* deleteBST(Booking* node, int code) {
    if (node == NULL) return NULL;
    if (code < node->code) {
        node->left = deleteBST(node->left, code);
    } else if (code > node->code) {
        node->right = deleteBST(node->right, code);
    } else {
        if (node->left == NULL) {
            Booking* r = node->right;
            delete node;
            bookingCount--;
            return r;
        }
        if (node->right == NULL) {
            Booking* l = node->left;
            delete node;
            bookingCount--;
            return l;
        }
        Booking* s = minNode(node->right);
        node->code = s->code;
        node->customer = s->customer;
        node->screeningId = s->screeningId;
        node->movie = s->movie;
        node->tickets = s->tickets;
        node->right = deleteBST(node->right, s->code);
    }
    return node;
}

void printBooking(Booking* b) {
    cout << "Code: " << b->code << " | " << b->customer << " | Screening: "
         << b->screeningId << " | " << b->movie << " | Tickets: " << b->tickets << "\n";
}

void inorder(Booking* node) {
    if (node == NULL) return;
    inorder(node->left);
    printBooking(node);
    inorder(node->right);
}

void preorder(Booking* node) {
    if (node == NULL) return;
    printBooking(node);
    preorder(node->left);
    preorder(node->right);
}

bool hasBookingFor(Booking* node, int screeningId) {
    if (node == NULL) return false;
    if (node->screeningId == screeningId) return true;
    return hasBookingFor(node->left, screeningId) || hasBookingFor(node->right, screeningId);
}

bool isStackEmpty() { return stackTop == NULL; }
int stackSize() { return refundCount; }
Refund* peekRefund() { return stackTop; }

void push(int code, string customer, int sId, string movie, int tickets) {
    Refund* n = new Refund;
    n->code = code;
    n->customer = customer;
    n->screeningId = sId;
    n->movie = movie;
    n->tickets = tickets;
    n->next = stackTop;
    stackTop = n;
    refundCount++;
}

bool pop(Refund& out) {
    if (isStackEmpty()) return false;
    Refund* temp = stackTop;
    out = *temp;
    stackTop = stackTop->next;
    delete temp;
    refundCount--;
    return true;
}

void showRefunds() {
    if (isStackEmpty()) {
        cout << "No refunds.\n";
        return;
    }
    Refund* cur = stackTop;
    while (cur != NULL) {
        cout << "Refund code: " << cur->code << " | " << cur->customer << " | "
             << cur->movie << " | Tickets: " << cur->tickets << "\n";
        cur = cur->next;
    }
}

int main() {
    addScreening(1, "Interstellar", "06:00 PM", 50, 120);
    addScreening(2, "Inception", "09:00 PM", 40, 100);

    while (true) {
        cout << "\n===== CINEMA TICKETING DESK =====\n";
        cout << "1. Add screening\n";
        cout << "2. Display screenings\n";
        cout << "3. Update screening\n";
        cout << "4. Delete screening\n";
        cout << "5. Search screening\n";
        cout << "6. Sort screenings by ID\n";
        cout << "7. Add ticket request\n";
        cout << "8. Display pending requests\n";
        cout << "9. Show front request\n";
        cout << "10. Process next request\n";
        cout << "11. Search booking\n";
        cout << "12. Display bookings (Inorder)\n";
        cout << "13. Display bookings (Preorder)\n";
        cout << "14. Refund booking\n";
        cout << "15. Display refund history\n";
        cout << "16. Peek latest refund\n";
        cout << "17. Undo latest refund\n";
        cout << "18. Show sizes\n";
        cout << "0. Exit\n";

        int choice = readInt("Choose: ");

        if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }

        switch (choice) {

        case 1: {
            int id = readInt("Screening ID: ");
            string movie, time;
            cout << "Movie name: ";
            getline(cin, movie);
            cout << "Time: ";
            getline(cin, time);
            int seats = readInt("Seats: ");
            int price = readInt("Price: ");
            if (id <= 0 || seats <= 0 || price <= 0) {
                cout << "ID, seats and price must be positive.\n";
            } else if (addScreening(id, movie, time, seats, price)) {
                cout << "Screening added.\n";
            } else {
                cout << "This ID already exists.\n";
            }
            break;
        }

        case 2:
            showScreenings();
            break;

        case 3: {
            int id = readInt("Screening ID to update: ");
            Screening* s = findScreening(id);
            if (s == NULL) {
                cout << "Screening not found.\n";
            } else if (hasBookingFor(root, id) || hasRequestFor(id)) {
                cout << "Rejected: this screening has bookings or pending requests.\n";
            } else {
                string movie, time;
                cout << "New movie name: ";
                getline(cin, movie);
                cout << "New time: ";
                getline(cin, time);
                int seats = readInt("New seats: ");
                if (seats <= 0) {
                    cout << "Seats must be positive.\n";
                } else {
                    s->movie = movie;
                    s->time = time;
                    s->seats = seats;
                    cout << "Screening updated.\n";
                }
            }
            break;
        }

        case 4: {
            int id = readInt("Screening ID to delete: ");
            if (hasBookingFor(root, id) || hasRequestFor(id)) {
                cout << "Rejected: this screening has bookings or pending requests.\n";
            } else if (deleteScreening(id)) {
                cout << "Screening deleted.\n";
            } else {
                cout << "Screening not found.\n";
            }
            break;
        }

        case 5: {
            int id = readInt("Screening ID: ");
            Screening* s = findScreening(id);
            if (s == NULL) {
                cout << "Screening not found.\n";
            } else {
                cout << "ID: " << s->id << " | " << s->movie << " | " << s->time
                     << " | Seats: " << s->seats << " | Price: " << s->price << "\n";
            }
            break;
        }

        case 6:
            sortScreenings();
            break;

        case 7: {
            string customer;
            cout << "Customer name: ";
            getline(cin, customer);
            int id = readInt("Screening ID: ");
            if (findScreening(id) == NULL) {
                cout << "Screening not found.\n";
                break;
            }
            int tickets = readInt("Number of tickets: ");
            if (tickets <= 0) {
                cout << "Tickets must be positive.\n";
                break;
            }
            enqueue(customer, id, tickets);
            cout << "Request added to queue.\n";
            break;
        }

        case 8:
            showQueue();
            break;

        case 9: {
            Request* f = frontRequest();
            if (f == NULL) {
                cout << "Queue is empty.\n";
            } else {
                cout << "Front: " << f->customer << " | Screening: " << f->screeningId
                     << " | Tickets: " << f->tickets << "\n";
            }
            break;
        }

        case 10: {
            Request r;
            if (!dequeue(r)) {
                cout << "Queue is empty.\n";
                break;
            }
            Screening* s = findScreening(r.screeningId);
            if (s == NULL || s->seats < r.tickets) {
                cout << "Request of " << r.customer << " rejected (no screening or not enough seats).\n";
                break;
            }
            bool ok = false;
            root = insertBST(root, nextCode, r.customer, s->id, s->movie, r.tickets, ok);
            if (ok) {
                s->seats -= r.tickets;
                cout << "Booking confirmed. Code: " << nextCode << "\n";
                nextCode++;
            }
            break;
        }

        case 11: {
            int code = readInt("Booking code: ");
            Booking* b = searchBST(root, code);
            if (b == NULL) cout << "Booking not found.\n";
            else printBooking(b);
            break;
        }

        case 12:
            if (isBSTEmpty()) cout << "No bookings.\n";
            else inorder(root);
            break;

        case 13:
            if (isBSTEmpty()) cout << "No bookings.\n";
            else preorder(root);
            break;

        case 14: {
            int code = readInt("Booking code to refund: ");
            Booking* b = searchBST(root, code);
            if (b == NULL) {
                cout << "Booking not found.\n";
                break;
            }
            Screening* s = findScreening(b->screeningId);
            if (s == NULL) {
                cout << "Refund rejected: screening not found.\n";
                break;
            }
            s->seats += b->tickets;
            push(b->code, b->customer, b->screeningId, b->movie, b->tickets);
            root = deleteBST(root, code);
            cout << "Refund done.\n";
            break;
        }

        case 15:
            showRefunds();
            break;

        case 16: {
            Refund* t = peekRefund();
            if (t == NULL) {
                cout << "Refund stack is empty.\n";
            } else {
                cout << "Latest refund: code " << t->code << " | " << t->customer
                     << " | Tickets: " << t->tickets << "\n";
            }
            break;
        }

        case 17: {
            Refund r;
            if (!pop(r)) {
                cout << "Refund stack is empty.\n";
                break;
            }
            Screening* s = findScreening(r.screeningId);
            if (s == NULL || s->seats < r.tickets) {
                cout << "Cannot undo (screening missing or seats taken).\n";
                push(r.code, r.customer, r.screeningId, r.movie, r.tickets);
                break;
            }
            bool ok = false;
            root = insertBST(root, r.code, r.customer, r.screeningId, r.movie, r.tickets, ok);
            s->seats -= r.tickets;
            cout << "Refund undone. Booking " << r.code << " restored.\n";
            break;
        }

        case 18:
            cout << "Screenings (list): " << screeningCount << " | Empty: " << (head == NULL ? "Yes" : "No") << "\n";
            cout << "Requests (queue): " << queueSize() << " | Empty: " << (isQueueEmpty() ? "Yes" : "No") << "\n";
            cout << "Bookings (BST): " << bstSize() << " | Empty: " << (isBSTEmpty() ? "Yes" : "No") << "\n";
            cout << "Refunds (stack): " << stackSize() << " | Empty: " << (isStackEmpty() ? "Yes" : "No") << "\n";
            break;

        default:
            cout << "Invalid option. Choose from 0 to 18.\n";
        }
    }
    return 0;
}
