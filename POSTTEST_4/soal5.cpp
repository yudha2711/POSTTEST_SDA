#include <iostream>
#include <string>
#include <iomanip> // untuk setw(), left, right, dll.
using namespace std;

// =============================
// Struktur Node untuk Circular Doubly Linked List
// =============================
struct Node {
    string itemName; // Menyimpan nama item (contohnya: nama item magic ML)
    Node* next;      // Pointer ke node berikutnya
    Node* prev;      // Pointer ke node sebelumnya
};

// =============================
// Fungsi untuk menambahkan node di akhir list (insertEnd)
// =============================
void insertEnd(Node *&head_ref, const string &name) {
    // Buat node baru
    Node *newNode = new Node{name, nullptr, nullptr};

    // Jika list kosong → node pertama menunjuk ke dirinya sendiri (circular)
    if (head_ref == nullptr) {
        newNode->next = newNode;
        newNode->prev = newNode;
        head_ref = newNode;
        return;
    }

    // Jika sudah ada node lain
    Node *tail = head_ref->prev;   // tail = node terakhir
    newNode->next = head_ref;      // node baru menunjuk ke head
    newNode->prev = tail;          // node baru menunjuk ke tail lama
    head_ref->prev = newNode;      // head.prev menunjuk ke node baru
    tail->next = newNode;          // tail.next menunjuk ke node baru
}

// =============================
// Fungsi untuk menukar posisi head dan tail TANPA menukar data
// =============================
void exchangeHeadAndTail(Node *&head_ref) {
    // Jika list kosong atau hanya berisi satu node → tidak perlu ditukar
    if (head_ref == nullptr || head_ref->next == head_ref) {
        return;
    }

    Node* head = head_ref;       // Simpan pointer ke head lama
    Node* tail = head_ref->prev; // Simpan pointer ke tail lama

    // Jika hanya dua node → cukup ubah head ke tail
    if (head->next == tail && tail->next == head) {
        head_ref = tail;
        return;
    }

    // Simpan node tetangga dari head dan tail
    Node* head_next = head->next; // node setelah head
    Node* tail_prev = tail->prev; // node sebelum tail

    // ===== Tahap 1: Putuskan koneksi lama dan sambungkan ulang =====
    head_next->prev = tail;   // node setelah head kini menunjuk ke tail
    tail_prev->next = head;   // node sebelum tail kini menunjuk ke head

    // ===== Tahap 2: Tukar posisi head dan tail =====
    tail->next = head_next;   // tail kini berada di depan head_next
    tail->prev = head;        // tail sebelumnya adalah head
    head->next = tail;        // head sekarang di belakang tail
    head->prev = tail_prev;   // node sebelum head adalah tail_prev

    // ===== Tahap 3: Update head_ref agar menunjuk ke tail lama =====
    head_ref = tail;
}

// =============================
// Fungsi untuk menampilkan isi list dalam bentuk tabel rapi
// =============================
void printList(Node *head_ref) {
    // Jika list kosong
    if (head_ref == nullptr) {
        cout << "List kosong" << endl;
        return;
    }

    // -------- Pass 1: Hitung jumlah item dan panjang nama terpanjang --------
    int count = 0;               // Jumlah total item
    size_t maxNameLen = 0;       // Panjang nama item terpanjang
    Node* cur = head_ref;
    do {
        ++count;
        maxNameLen = max(maxNameLen, cur->itemName.length());
        cur = cur->next;
    } while (cur != head_ref);   // berhenti jika sudah kembali ke head

    // -------- Tentukan lebar kolom --------
    int numWidth = to_string(count).length();               // lebar kolom nomor
    size_t contentWidth = numWidth + 2 + maxNameLen;        // total lebar isi tabel
    string header = "MAGIC ITEM LIST";                      // judul tabel
    if (header.length() > contentWidth) contentWidth = header.length(); // sesuaikan bila header lebih panjang

    // -------- Cetak border atas --------
    string top = "+" + string(contentWidth + 2, '-') + "+";
    cout << top << "\n";

    // -------- Cetak header (judul di tengah) --------
    size_t leftPad = (contentWidth - header.length()) / 2;
    size_t rightPad = contentWidth - leftPad - header.length();
    cout << "| " << string(leftPad, ' ') << header << string(rightPad, ' ') << " |\n";

    // -------- Cetak garis pemisah header --------
    cout << "+" << string(contentWidth + 2, '=') << "+\n";

    // -------- Cetak isi tabel --------
    cur = head_ref;
    int idx = 1;
    do {
        cout << "| "
             << setw(numWidth) << right << idx << ". "      // nomor rata kanan
             << left << setw((int)maxNameLen) << cur->itemName // nama rata kiri
             << " |\n";
        cur = cur->next;
        ++idx;
    } while (cur != head_ref);

    // -------- Cetak border bawah --------
    cout << top << "\n";
}

// =============================
// Fungsi utama (main program)
// =============================
int main() {
    Node *head = nullptr; // Awalnya list kosong

    // Tambahkan minimal 10 Magic Items Mobile Legends
    insertEnd(head, "Enchanted Talisman");
    insertEnd(head, "Lightning Truncheon");
    insertEnd(head, "Holy Crystal");
    insertEnd(head, "Divine Glaive");
    insertEnd(head, "Genius Wand");
    insertEnd(head, "Clock of Destiny");
    insertEnd(head, "Blood Wings");
    insertEnd(head, "Concentrated Energy");
    insertEnd(head, "Ice Queen Wand");
    insertEnd(head, "Fleeting Time");

    // ======= Sebelum pertukaran head & tail =======
    cout << "\nSebelum exchange head dan tail:\n";
    printList(head);

    // ======= Lakukan pertukaran head & tail =======
    exchangeHeadAndTail(head);

    // ======= Setelah pertukaran =======
    cout << "\nSetelah exchange head dan tail:\n";
    printList(head);

    return 0;
}
