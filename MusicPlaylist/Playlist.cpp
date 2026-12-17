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
        } else {
        r = p->firstMusic;

        while (r->next != nullptr) {
            r = r->next;
        }
        r->next = q;
        q->prev = r;
        }
    }
}



adrPlaylist searchPlaylist (listPlaylist L, string nama) {
    adrPlaylist p;
    p = L.first ;

    while (p != nullptr) {
        if (p->info.nama == nama){
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void displayPlaylist (listPlaylist L) {
    adrPlaylist p;
    adrMusic q;

    p = L.first;

    while (p != nullptr) {
        cout << "\nPlaylist: " << p->info.nama << " (" << p->info.genre << ") ";
        cout << "\nMusic : ";
        q = p->firstMusic;
        while (q != nullptr) {
            cout << q->info.nama << "( " << q->info.genre << ", " << q->info.author << " )";

            if (q->next != nullptr) {
                cout << ", ";
            }
            q = q->next;
        }
        p = p->next;
    }
}
