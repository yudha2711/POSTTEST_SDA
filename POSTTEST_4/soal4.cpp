#include <iostream>
using namespace std;

// Struktur Node untuk Circular Doubly Linked List
struct Node {
    int data;    // Nilai data yang disimpan di node
    Node* next;  // Pointer ke node berikutnya
    Node* prev;  // Pointer ke node sebelumnya
};

// Fungsi untuk menyisipkan node baru dalam urutan yang terurut (ascending)
void sortedInsert(Node *&head_ref, int data) {
    // Buat node baru
    Node* newNode = new Node{data, nullptr, nullptr};

    // Kasus 1: List masih kosong → node pertama menunjuk ke dirinya sendiri
    if (head_ref == nullptr) {
        newNode->next = newNode;
        newNode->prev = newNode;
        head_ref = newNode;
        return;
    }

    Node* current = head_ref;

    // Kasus 2: Data baru lebih kecil dari head → sisipkan di awal
    if (data < head_ref->data) {
        Node* tail = head_ref->prev;   // Node terakhir (sebelum head)
        
        // Hubungkan node baru ke head dan tail
        newNode->next = head_ref;
        newNode->prev = tail;

        // Hubungkan tail dan head ke node baru
        tail->next = newNode;
        head_ref->prev = newNode;

        // Update head menjadi node baru
        head_ref = newNode;
        return;
    }

    // Kasus 3: Sisipkan di tengah atau di akhir
    // Cari posisi di mana data baru harus dimasukkan (urutan menaik)
    while (current->next != head_ref && current->next->data < data) {
        current = current->next;
    }

    // Sisipkan setelah node 'current'
    newNode->next = current->next;
    newNode->prev = current;

    // Perbarui hubungan antar node
    current->next->prev = newNode;
    current->next = newNode;
}

// Fungsi untuk menampilkan isi list
void printList(Node *head_ref) {
    if (head_ref == nullptr) {
        cout << "List kosong" << endl;
        return;
    }

    Node *current = head_ref;
    // Karena circular, gunakan do-while untuk menampilkan semua node
    do {
        cout << current->data << " ";
        current = current->next;
    } while (current != head_ref);

    cout << endl;
}

int main() {
    Node *head = nullptr; // Awalnya list kosong

    // Test sorted insert
    sortedInsert(head, 30);
    sortedInsert(head, 10);
    sortedInsert(head, 40);
    sortedInsert(head, 20);

    cout << "Circular Doubly Linked List: ";
    printList(head);

    return 0;
}
