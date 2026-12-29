#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "Playlist.h"

using namespace std;

static void printCards(listPlaylist L) {
    if (isEmptyPlaylist(L)) {
        cout << "\n[ Belum ada playlist ]\n";
        return;
    }

    const int boxWidth = 26;
    adrPlaylist curr = L.first;
    int idx = 0;

    while (curr != nullptr) {
        vector<adrPlaylist> batch;
        int i = 0;
        while (curr != nullptr && i < 3) {
            batch.push_back(curr);
            curr = curr->next;
            i++;
        }

        // Garis atas tiap kotak
        for (size_t k = 0; k < batch.size(); k++) {
            cout << "+" << string(boxWidth, '-') << "+  ";
        }
        cout << "\n";

        // Baris 1: nomor & nama playlist
        for (size_t k = 0; k < batch.size(); k++) {
            string line = "#" + to_string(++idx) + " " + batch[k]->info.nama;
            if ((int)line.size() > boxWidth - 2) line = line.substr(0, boxWidth - 5) + "...";
            cout << "| " << line << string(boxWidth - 1 - (int)line.size(), ' ') << "|  ";
        }
        cout << "\n";

        // Baris 2: genre
        for (size_t k = 0; k < batch.size(); k++) {
            string line = "genre: " + batch[k]->info.genre;
            if ((int)line.size() > boxWidth - 2) line = line.substr(0, boxWidth - 5) + "...";
            cout << "| " << line << string(boxWidth - 1 - (int)line.size(), ' ') << "|  ";
        }
        cout << "\n";

        // Separator dalam kotak
        for (size_t k = 0; k < batch.size(); k++) {
            cout << "|" << string(boxWidth, '-') << "|  ";
        }
        cout << "\n";

        // Hitung tinggi maksimum musik di batch ini
        size_t maxMusic = 1;
        for (adrPlaylist pl : batch) {
            size_t cnt = 0;
            for (adrMusic m = pl->firstMusic; m != nullptr; m = m->next) cnt++;
            maxMusic = max(maxMusic, cnt);
        }

        // Cetak daftar musik baris per baris
        for (size_t row = 0; row < maxMusic; row++) {
            for (adrPlaylist pl : batch) {
                adrMusic m = pl->firstMusic;
                for (size_t r = 0; r < row && m != nullptr; r++) m = m->next;

                string line;
                if (row == 0 && m == nullptr) {
                    line = "(kosong)";
                } else if (m != nullptr) {
                    line = "- " + m->info.nama;
                } else {
                    line = "";
                }

                if ((int)line.size() > boxWidth - 2) line = line.substr(0, boxWidth - 5) + "...";
                cout << "| " << line << string(boxWidth - 1 - (int)line.size(), ' ') << "|  ";
            }
            cout << "\n";
        }

        // Garis bawah tiap kotak
        for (size_t k = 0; k < batch.size(); k++) {
            cout << "+" << string(boxWidth, '-') << "+  ";
        }
        cout << "\n\n";
    }
}

int main() {
    listPlaylist L;
    createPlaylist(L);

    int pilihan = -1;
    while (true) {
        printCards(L);

        cout << "Menu: [1] Tambah Playlist  [2] Tambah Musik  [3] Edit Playlist\n"
             << "      [4] Hapus Musik      [5] Hapus Playlist [6] Cari Playlist  [0] Keluar\n"
             << "Pilih: ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore();

        if (pilihan == 0) break;

        if (pilihan == 1) {
            int n;
            cout << "Jumlah playlist: ";
            cin >> n;
            cin.ignore();
            for (int i = 0; i < n; i++) {
                string nama, genre;
                cout << "Nama playlist ke-" << (i + 1) << ": ";
                getline(cin, nama);
                cout << "Genre playlist ke-" << (i + 1) << ": ";
                getline(cin, genre);
                addPlaylist(L, createElmPlaylist(nama, genre));
            }
        } else if (pilihan == 2) {
            if (isEmptyPlaylist(L)) {
                cout << "Buat playlist dulu.\n";
                continue;
            }
            while (true) {
                int jml;
                cout << "Jumlah musik (0 untuk stop): ";
                cin >> jml;
                cin.ignore();
                if (jml == 0) break;

                for (int i = 0; i < jml; i++) {
                    string target, nama, genre, author;
                    if (L.first == L.last) {
                        target = L.first->info.nama;
                        cout << "Target otomatis: " << target << "\n";
                    } else {
                        cout << "Nama playlist tujuan: ";
                        getline(cin, target);
                    }
                    cout << "Nama musik: ";
                    getline(cin, nama);
                    cout << "Genre musik: ";
                    getline(cin, genre);
                    cout << "Author: ";
                    getline(cin, author);

                    adrPlaylist dummy = nullptr;
                    addMusic(L, dummy, createElmMusic(nama, genre, author), target);
                    cout << "\n";
                }
            }
        } else if (pilihan == 3) {
            string lama, baru, genreBaru;
            cout << "Nama playlist yang diedit: ";
            getline(cin, lama);
            cout << "Nama baru: ";
            getline(cin, baru);
            cout << "Genre baru: ";
            getline(cin, genreBaru);
            editPlaylist(L, lama, baru, genreBaru);
            cout << "\n";
        } else if (pilihan == 4) {
            string target, namaMusik;
            cout << "Nama playlist: ";
            getline(cin, target);
            adrPlaylist pl = searchPlaylist(L, target);
            if (pl == nullptr) {
                cout << "Playlist tidak ditemukan.\n";
            } else {
                cout << "Nama musik yang dihapus: ";
                getline(cin, namaMusik);
                deleteMusic(pl, namaMusik);
                cout << "\n";
            }
        } else if (pilihan == 5) {
            string target;
            cout << "Nama playlist yang dihapus: ";
            getline(cin, target);
            deletePlaylist(L, target);
            cout << "\n";
        } else if (pilihan == 6) {
            string cari;
            cout << "Cari playlist: ";
            getline(cin, cari);
            adrPlaylist hasil = searchPlaylist(L, cari);
            if (hasil == nullptr) {
                cout << "Tidak ditemukan.\n";
            } else {
                cout << "Ditemukan: " << hasil->info.nama << " (" << hasil->info.genre << ")\n";
            }
        }
    }

    return 0;
}
