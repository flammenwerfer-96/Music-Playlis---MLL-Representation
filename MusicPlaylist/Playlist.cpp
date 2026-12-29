#include "Playlist.h"
#include <iostream>;

using namespace std;

void createPlaylist (listPlaylist &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyPlaylist (listPlaylist L) {
    if (L.first == nullptr) {
        return true;
    } else {
        return false;
    }
}

bool isEmptyMusic (adrPlaylist p) {
    if (p->firstMusic == nullptr){
        return true;
    } else {
        return false;
    }
}


adrPlaylist createElmPlaylist (string nama, string genre) {
    adrPlaylist p;

    p = new elmPlaylist;

    p->info.nama = nama;
    p->info.genre = genre;

    p->next = nullptr;
    p->prev = nullptr;
    p->firstMusic = nullptr;
    p->lastMusic = nullptr;

    return p;
}


adrMusic createElmMusic (string nama, string genre, string author) {
    adrMusic q;

    q = new elmMusic;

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
        L.last =p;
    }
}

void addMusic (listPlaylist L, adrPlaylist p, adrMusic q, string nama) {
    adrMusic r;
    p = searchPlaylist(L,nama);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan";
    } else {
        if (isEmptyMusic(p)) {
            p->firstMusic = q;
            p->lastMusic = q;
        } else {
            p->lastMusic->next = q;
            q->prev = p->lastMusic;
            p->lastMusic = q;
        }

        cout << "Music berhasil ditambahkan!";
    }
}



adrPlaylist searchPlaylist (listPlaylist L, string nama) {
    adrPlaylist p;
    p = L.first ;

    while (p != nullptr) {
        if (p->info.nama == nama ){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrMusic searchMusic (listPlaylist L, string nama) {
    adrPlaylist p = L.first;
    adrMusic q;

    while (p != nullptr) {
        q = p->firstMusic;

        while (q != nullptr) {
            if (q->info.nama == nama) {
                return q;
            }

            q = q->next;
        }

        p = p->next;
}
}

void displayPlaylist (listPlaylist L) {
    adrPlaylist p;
    adrMusic q;

    p = L.first;

    while (p != nullptr) {
        cout << "\nPlaylist: " << p->info.nama << " (" << p->info.genre << ") ";
        cout << "\nMusic :";
        q = p->firstMusic;
        while (q != nullptr) {
            cout << "\n-"<< q->info.nama << " (" << q->info.genre << ", " << q->info.author << ") ";

            q = q->next;

        }
        p = p->next;
        cout << "\n";
        }
}

void deleteMusic (adrPlaylist q, string namaMusic) {
    adrMusic p = q->firstMusic;

    while (p != nullptr && p->info.nama != namaMusic) {
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Music tidak ditemukan! ";
    } else {
        if (p->prev == nullptr && p->next == nullptr) {
            q->firstMusic = nullptr;
        } else if ( p == q->firstMusic) {
            q->firstMusic = p->next;
            q->firstMusic->prev =nullptr;
        } else if (p == q->lastMusic) {
            p->prev->next = nullptr;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }
        cout << "Music berhasil dihapus!";
    }
}

void deletePlaylist (listPlaylist &L, string namaPlaylist) {
    adrPlaylist p = searchPlaylist(L,namaPlaylist);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan";
        return;
    } else {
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
            p->next->prev =p->prev;
        }
        cout << "Playlist berhasil dihapus!";
    }
}

void editPlaylist (listPlaylist &L, string namaLama, string namaBaru, string genreBaru) {
    adrPlaylist p = searchPlaylist(L,namaLama);

    if (p == nullptr) {
        cout << "Playlist tidak ditemukan";
    } else {
        p->info.nama = namaBaru;
        p->info.genre = genreBaru;
        cout << "Playlist berhasil diubah";
    }
}

