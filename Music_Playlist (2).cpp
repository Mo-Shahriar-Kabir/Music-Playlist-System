#include <iostream>
#include <string>
using namespace std;

// ===== Mohammad Shahriar Kabir: Song structure =====
struct Song {
    string name;
    string artist;
};

// ===== S M Abdulla Maruf: lowercase helper (for case-insensitive search) =====
string makeLowercase(string text) {
    int length = text.length();
    for (int i = 0; i < length; i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}


// ===== Md. Zahid Hossen Majumder: Queue for the play history (QueueNode, HistoryQueue) =====
struct QueueNode {
    Song song;
    QueueNode* next;
};

class HistoryQueue {
public:
    QueueNode* front;
    QueueNode* rear;
    int size;

    HistoryQueue() {
        front = NULL;
        rear = NULL;
        size = 0;
    }

    void enqueue(Song s) {
        QueueNode* newNode = new QueueNode;
        newNode->song = s;
        newNode->next = NULL;

        if (front == NULL) {
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;

        if (size > 5) {
            dequeue();
        }
    }

    void dequeue() {
        if (front == NULL) {
            return;
        }
        QueueNode* oldFront = front;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete oldFront;
        size--;
    }

    void display() {
        if (front == NULL) {
            cout << "History is empty.\n";
            return;
        }
        cout << "--- History (oldest to newest) ---\n";
        QueueNode* temp = front;
        int number = 1;
        while (temp != NULL) {
            cout << number << ". " << temp->song.name
                 << " - " << temp->song.artist << "\n";
            temp = temp->next;
            number++;
        }
    }
};


// ===== Mohammad Shahriar Kabir: Doubly linked list node =====
struct Node {
    Song song;
    Node* prev;
    Node* next;
};

class Playlist {
public:
    Node* head;
    Node* tail;
    Node* current;
    HistoryQueue history;

    Playlist() {
        head = NULL;
        tail = NULL;
        current = NULL;
    }

    // ===== S M Abdulla Maruf: Find a song by name =====
    Node* findSong(string name) {
        Node* temp = head;
        while (temp != NULL) {
            if (makeLowercase(temp->song.name) == makeLowercase(name)) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL;
    }

    // ===== Mohammad Shahriar Kabir: Add song =====
    void addSong(string name, string artist) {
        Node* newNode = new Node;
        newNode->song.name = name;
        newNode->song.artist = artist;
        newNode->next = NULL;
        newNode->prev = tail;

        if (head == NULL) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        cout << "Song added.\n";
    }

    // ===== Mohammad Shahriar Kabir: Remove song =====
    void removeSong(string name) {
        Node* target = findSong(name);
        if (target == NULL) {
            cout << "Song not found.\n";
            return;
        }

        if (current == target) {
            current = NULL;
        }

        if (target->prev != NULL) {
            target->prev->next = target->next;
        } else {
            head = target->next;
        }

        if (target->next != NULL) {
            target->next->prev = target->prev;
        } else {
            tail = target->prev;
        }

        delete target;
        cout << "Song removed.\n";
    }

    // ===== S M Abdulla Maruf: Search song =====
    void searchSong(string name) {
        Node* found = findSong(name);
        if (found == NULL) {
            cout << "Song not found.\n";
        } else {
            cout << "Found: " << found->song.name
                 << " - " << found->song.artist << "\n";
        }
    }

    // ===== Mohammad Shahriar Kabir: Display playlist =====
    void display() {
        if (head == NULL) {
            cout << "Playlist is empty.\n";
            return;
        }
        cout << "--- Playlist ---\n";
        Node* temp = head;
        int number = 1;
        while (temp != NULL) {
            cout << number << ". " << temp->song.name
                 << " - " << temp->song.artist;
            if (temp == current) {
                cout << "   <-- playing";
            }
            cout << "\n";
            temp = temp->next;
            number++;
        }
    }

    // ===== S M Abdulla Maruf: Play functions (play, play from first, play by name, next, previous) =====
    void play(Node* node) {
        current = node;
        history.enqueue(node->song);
        cout << "Now playing: " << node->song.name
             << " - " << node->song.artist << "\n";
    }

    void playFromStart() {
        if (head == NULL) {
            cout << "Playlist is empty.\n";
        } else {
            play(head);
        }
    }

    void playByName(string name) {
        Node* found = findSong(name);
        if (found == NULL) {
            cout << "Song not found.\n";
        } else {
            play(found);
        }
    }

    void playNext() {
        if (head == NULL) {
            cout << "Playlist is empty.\n";
        } else if (current == NULL) {
            play(head);
        } else if (current->next == NULL) {
            play(head);
        } else {
            play(current->next);
        }
    }

    void playPrevious() {
        if (head == NULL) {
            cout << "Playlist is empty.\n";
        } else if (current == NULL) {
            play(tail);
        } else if (current->prev == NULL) {
            play(tail);
        } else {
            play(current->prev);
        }
    }

    // ===== Md. Zahid Hossen Majumder: Display history =====
    void showHistory() {
        history.display();
    }
};


// ===== Md. Zahid Hossen Majumder: Main menu and input handling =====
int main() {
    Playlist playlist;
    int choice = -1;
    string name, artist;

    while (choice != 0) {
        cout << "\n===== MUSIC PLAYLIST SYSTEM =====\n";
        cout << "1. Add song\n";
        cout << "2. Remove song\n";
        cout << "3. Search song\n";
        cout << "4. Display playlist\n";
        cout << "5. Play song (from the first)\n";
        cout << "6. Play song by name\n";
        cout << "7. Play next\n";
        cout << "8. Play previous\n";
        cout << "9. Display history\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(1000, '\n');

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        cout << "\n";

        if (choice == 1) {
            cout << "Song name: ";
            getline(cin, name);
            cout << "Artist name: ";
            getline(cin, artist);
            playlist.addSong(name, artist);
        }
        else if (choice == 2) {
            cout << "Song name to remove: ";
            getline(cin, name);
            playlist.removeSong(name);
        }
        else if (choice == 3) {
            cout << "Song name to search: ";
            getline(cin, name);
            playlist.searchSong(name);
        }
        else if (choice == 4) {
            playlist.display();
        }
        else if (choice == 5) {
            playlist.playFromStart();
        }
        else if (choice == 6) {
            cout << "Song name to play: ";
            getline(cin, name);
            playlist.playByName(name);
        }
        else if (choice == 7) {
            playlist.playNext();
        }
        else if (choice == 8) {
            playlist.playPrevious();
        }
        else if (choice == 9) {
            playlist.showHistory();
        }
        else if (choice == 0) {
            cout << "Goodbye!\n";
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}
