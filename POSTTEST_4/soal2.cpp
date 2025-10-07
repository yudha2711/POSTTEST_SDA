#include <iostream>
#include <string>
using namespace std;

// Struktur node untuk implementasi stack menggunakan linked list
struct Node {
    char data;   // Menyimpan karakter (kurung buka)
    Node* next;  // Pointer ke node berikutnya
};

// Fungsi push: menambahkan elemen baru ke atas stack
void push(Node*& top, char data) {
    // Buat node baru dan arahkan next-nya ke top lama
    Node* newNode = new Node{data, top};
    // Jadikan node baru sebagai top baru
    top = newNode;
}

// Fungsi pop: menghapus elemen paling atas dari stack dan mengembalikan nilainya
char pop(Node*& top) {
    // Jika stack kosong, kembalikan karakter null
    if (top == nullptr) return '\0';

    // Simpan node teratas untuk dihapus
    Node* temp = top;
    char poppedValue = temp->data;
    // Geser top ke node berikutnya
    top = top->next;
    // Hapus node lama untuk mencegah memory leak
    delete temp;
    // Kembalikan karakter yang di-pop
    return poppedValue;
}

// Fungsi utama: memeriksa apakah tanda kurung seimbang atau tidak
bool areBracketsBalanced(string expr) {
    Node* stackTop = nullptr; // Stack kosong di awal

    // Loop melalui setiap karakter dalam string
    for (char c : expr) {
        // Jika karakter adalah kurung buka, masukkan ke stack
        if (c == '(' || c == '{' || c == '[') {
            push(stackTop, c);
        }
        // Jika karakter adalah kurung tutup
        else if (c == ')' || c == '}' || c == ']') {
            // Jika tidak ada kurung buka yang cocok, maka tidak seimbang
            if (stackTop == nullptr) return false;

            // Ambil karakter teratas dari stack
            char topChar = pop(stackTop);

            // Cek apakah pasangan kurung cocok
            if ((c == ')' && topChar != '(') ||
                (c == '}' && topChar != '{') ||
                (c == ']' && topChar != '[')) {
                return false; // Tidak cocok, berarti tidak seimbang
            }
        }
    }

    // Setelah semua karakter diperiksa, stack harus kosong agar seimbang
    return (stackTop == nullptr);
}

int main() {
    string expr1 = "{[()]}"; // Kurung seimbang
    cout << expr1 << " -> "
         << (areBracketsBalanced(expr1) ? "Seimbang" : "Tidak Seimbang")
         << endl;

    string expr2 = "{[(])}"; // Kurung tidak seimbang
    cout << expr2 << " -> "
         << (areBracketsBalanced(expr2) ? "Seimbang" : "Tidak Seimbang")
         << endl;

    return 0;
}
