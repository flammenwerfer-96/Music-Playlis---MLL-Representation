#include "Playlist.h"
#include <iostream>

using namespace std;

void createPlaylist (listPlaylist &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyPlaylist (listPlaylist L) {
    return L.first == nullptr;
}

bool isEmptyMusic (adrPlaylist p) {
    if (p == nullptr) return true;
    return p->firstMusic == nullptr;
}

adrPlaylist createElmPlaylist (string nama, string genre) {
    adrPlaylist p = new elmPlaylist;
    p->info.nama = nama;
    p->info.genre = genre;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstMusic = nullptr;
    p->lastMusic = nullptr;
    return p;
}

adrMusic createElmMusic (string nama, string genre, string author) {
    adrMusic q = new elmMusic;
    q->info.nama = nama;
    q->info.genre = genre;
    q->info.author = author;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void addPlaylist (listPlaylist &L, adrPlaylist p) {
    if (isEmptyPlaylist(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

void addMusic (listPlaylist L, adrPlaylist p, adrMusic q, string nama) {
    p = searchPlaylist(L, nama);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan";
        delete q;
    } else {
        if (isEmptyMusic(p)) {
            p->firstMusic = q;
            p->lastMusic = q;
        } else {
            p->lastMusic->next = q;
            q->prev = p->lastMusic;
            p->lastMusic = q;
        }
    }
}

adrPlaylist searchPlaylist (listPlaylist L, string nama) {
    adrPlaylist p = L.first;
    while (p != nullptr) {
        if (p->info.nama == nama) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrMusic searchMusic (listPlaylist L, adrPlaylist p, string namaMusic) {
    adrMusic q = p->firstMusic;
        while (q != nullptr) {
            if (q->info.nama == namaMusic) {
                return q;
            }
            q = q->next;
        }
    return nullptr;
}

void searchMusicAllPlaylist (listPlaylist L, string nama) {
    adrPlaylist p = L.first;
    adrMusic q;
    bool found = false;
    int jumlah = 0;

    while (p != nullptr) {
        q = p->firstMusic;

        while (q != nullptr) {
            if (q->info.nama == nama) {

                cout << "\n-----------------------";
                cout << "\nMusic ditemukan!";
                cout << "\nPlaylist : " << p->info.nama;
                cout << "\nNama : " << q->info.nama;
                cout << "\nGenre : " << q->info.genre;
                cout << "\nAuthor : " << q->info.author;
                cout << "\n-----------------------";
                found = true;
                jumlah++;
            }
            q = q->next;
        }
        p = p->next;
    }

    if (!found) {
        cout << "\nMusic tidak ditemukan!";
    } else {
        cout << "\nTotal music ditemukan: " << jumlah << endl;
    }

}

void displayPlaylist (listPlaylist L) {
    adrPlaylist p = L.first;
    while (p != nullptr) {
        cout << "\nPlaylist: " << p->info.nama << " (" << p->info.genre << ") ";
        cout << "\nMusic :";
        adrMusic q = p->firstMusic;
        while (q != nullptr) {
            cout << "\n- " << q->info.nama << " (" << q->info.genre << ", " << q->info.author << ")";
            q = q->next;
        }
        p = p->next;
        cout << "\n";
    }
}

void deleteMusic (adrPlaylist q, string namaMusic) {
    if (q == nullptr) {
        cout << "Playlist tidak ditemukan!";
        return;
    }

    adrMusic p = q->firstMusic;
    while (p != nullptr && p->info.nama != namaMusic) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Music tidak ditemukan!";
    } else {
        if (p == q->firstMusic && p == q->lastMusic) {
            q->firstMusic = nullptr;
            q->lastMusic = nullptr;
        } else if (p == q->firstMusic) {
            q->firstMusic = p->next;
            q->firstMusic->prev = nullptr;
        } else if (p == q->lastMusic) {
            q->lastMusic = p->prev;
            q->lastMusic->next = nullptr;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }
        delete p;
        cout << "Music berhasil dihapus!";
    }
}

void deletePlaylist (listPlaylist &L, string namaPlaylist) {
    adrPlaylist p = searchPlaylist(L, namaPlaylist);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan";
        return;
    }

    while (p->firstMusic != nullptr) {
        deleteMusic(p, p->firstMusic->info.nama);
    }

    if (p == L.first && p == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = nullptr;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }

    delete p;
    cout << "Playlist berhasil dihapus!";
}

void editPlaylist (listPlaylist &L, string namaLama, string namaBaru, string genreBaru) {
    adrPlaylist p = searchPlaylist(L, namaLama);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan";
    } else {
        p->info.nama = namaBaru;
        p->info.genre = genreBaru;
        cout << "Playlist berhasil diubah";
    }
}

void playMusicByPlaylist (listPlaylist L, string namaPlaylist) {
    adrPlaylist p = searchPlaylist(L, namaPlaylist);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan!" << endl;

    } else if (p->firstMusic == nullptr) {
        cout << "Playlist masih kosong!" << endl;

    } else {
        adrMusic current = p->firstMusic;
        char pilihan;

        do {
            cout << "\n========================";
            cout << "\n      Now Playing       ";
            cout << "\n========================" << endl;

            cout << "Playlist : " << p->info.nama << " - " << p->info.genre << endl;

            cout << "\n" << current->info.nama << " - " << current->info.author << endl;

            cout << "\n========================";
            cout << "\n[N] Next Music";
            cout << "\n[P] Previous Music";
            cout << "\n[Q] Quit";
            cout << "\n========================";
            cout << "\n Pilihan = ";
            cin >> pilihan;

            if (pilihan == 'N' || pilihan == 'n') {

                if (current->next != nullptr) {
                    current = current->next;
                } else {
                    current = p->firstMusic;
                }

            } else if (pilihan == 'P' || pilihan == 'p') {

                if (current->prev != nullptr) {
                    current = current->prev;
                } else {
                    current = p->lastMusic;
                }
            } else if (pilihan == 'Q' || pilihan == 'q') {

                cout << "\n Keluar dari music player..." << endl;

            } else {

                cout << "\n Pilihan tidak valid !" << endl;

            }
        } while (pilihan != 'Q' && pilihan != 'q');
    }
}

void playSelectedMusic (listPlaylist L, string namaPlaylist, string namaMusic) {
    adrPlaylist p = searchPlaylist(L,namaPlaylist);
    adrMusic current = searchMusic(L,p,namaMusic);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan!" << endl;
    } else if (current == nullptr) {
        cout << "Music tidak ditemukan!" << endl;
    } else if (p->firstMusic == nullptr) {
        cout << "Playlist masih kosong!" << endl;
    } else {
        char pilihan;

        do {
            cout << "\n========================";
            cout << "\n      Now Playing       ";
            cout << "\n========================" << endl;

            cout << "Playlist : " << p->info.nama << " - " << p->info.genre << endl;

            cout << "\n" << current->info.nama << " - " << current->info.author << endl;

            cout << "\n========================";
            cout << "\n[N] Next Music";
            cout << "\n[P] Previous Music";
            cout << "\n[Q] Quit";
            cout << "\n========================";
            cout << "\n Pilihan = ";
            cin >> pilihan;

            if (pilihan == 'N' || pilihan == 'n') {

                if (current->next != nullptr) {
                    current = current->next;
                } else {
                    current = p->firstMusic;
                }

            } else if (pilihan == 'P' || pilihan == 'p') {

                if (current->prev != nullptr) {
                    current = current->prev;
                } else {
                    current = p->lastMusic;
                }
            } else if (pilihan == 'Q' || pilihan == 'q') {

                cout << "\n Keluar dari music player..." << endl;

            } else {

                cout << "\n Pilihan tidak valid !" << endl;

            }
        } while (pilihan != 'Q' && pilihan != 'q');
    }
}


