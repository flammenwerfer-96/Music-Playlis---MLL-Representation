#ifndef PLAYLIST_H_INCLUDED
#define PLAYLIST_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

typedef struct elmPlaylist *adrPlaylist;
typedef struct elmMusic *adrMusic;

struct Playlist {
    string nama;
    string genre;
};

struct Music {
    string nama;
    string genre;
    string author;
};

struct elmPlaylist {
    Playlist info;
    adrPlaylist next;
    adrPlaylist prev;
    adrMusic firstMusic;
    adrMusic lastMusic;
};

struct elmMusic {
    Music info;
    adrMusic next;
    adrMusic prev;
};

struct listPlaylist {
    adrPlaylist first;
    adrPlaylist last;
};

void createPlaylist (listPlaylist &L);
bool isEmptyPlaylist (listPlaylist L);
bool isEmptyMusic (adrPlaylist p);
adrPlaylist createElmPlaylist (string nama, string genre);
adrMusic createElmMusic (string nama, string genre, string author);
void addPlaylist (listPlaylist &L, adrPlaylist p);
void addMusic (listPlaylist L, adrPlaylist p, adrMusic q, string nama);
adrPlaylist searchPlaylist (listPlaylist L, string nama);
adrMusic searchMusic (listPlaylist L, adrPlaylist p, string nama);
void searchMusicAllPlaylist (listPlaylist L, string nama);
void displayPlaylist (listPlaylist L);
void deleteMusic (adrPlaylist q, string namaMusic);
void deletePlaylist (listPlaylist &L, string namaPlaylist);
void editPlaylist (listPlaylist &L, string namaLama, string namaBaru, string genreBaru);
void playMusicByPlaylist (listPlaylist L, string namaPlaylist);
void playSelectedMusic (listPlaylist L, string namaPlaylist, string namaMusic);

#endif // PLAYLIST_H_INCLUDED
