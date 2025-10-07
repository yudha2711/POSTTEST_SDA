#include <iostream>
#include <string>
using namespace std;

// Struktur Node untuk queue (antrian)
struct Node {
    string document; // Menyimpan nama dokumen
    Node* next;      // Pointer ke node berikutnya
};

// Fungsi enqueue: menambahkan dokumen ke belakang antrian
void enqueue(Node*& front, Node*& rear, string document) {
    // Buat node baru dengan data dokumen dan pointer next = nullptr
    Node* newNode = new Node{document, nullptr};

    // Jika antrian kosong, front dan rear sama-sama menunjuk ke node baru
    if (front == nullptr) {
        front = rear = newNode;
    } 
    // Jika antrian tidak kosong
    else {
        rear->next = newNode; // Hubungkan node terakhir dengan node baru
        rear = newNode;       // Update posisi rear ke node baru
    }
}

// Fungsi dequeue: menghapus dan mengambil dokumen dari depan antrian
string dequeue(Node*& front, Node*& rear) {
    // Jika antrian kosong, kembalikan string kosong
    if (front == nullptr) return "";

    // Simpan nama dokumen di node terdepan
    string doc = front->document;
    // Simpan node terdepan sementara untuk dihapus
    Node* temp = front;
    // Geser pointer front ke node berikutnya
    front = front->next;

    // Jika setelah dequeue antrian menjadi kosong, reset rear juga
    if (front == nullptr) {
        rear = nullptr;
    }

    // Hapus node lama untuk mencegah memory leak
    delete temp;
    // Kembalikan nama dokumen yang dihapus
    return doc;
}

// Fungsi untuk memproses semua dokumen dalam antrian
void processAllDocuments(Node*& front, Node*& rear) {
    // Selama antrian masih ada, ambil satu per satu dan tampilkan
    while (front != nullptr) {
        string doc = dequeue(front, rear);
        cout << "Memproses: " << doc << endl;
    }
}

int main() {
    // Inisialisasi antrian kosong
    Node* front = nullptr;
    Node* rear = nullptr;

    // Tambahkan beberapa dokumen ke antrian printer
    enqueue(front, rear, "Document1.pdf");
    enqueue(front, rear, "Report.docx");
    enqueue(front, rear, "Presentation.pptx");

    // Tampilkan proses pencetakan
    cout << "Memulai pemrosesan antrian printer:" << endl;
    processAllDocuments(front, rear);

    return 0;
}
