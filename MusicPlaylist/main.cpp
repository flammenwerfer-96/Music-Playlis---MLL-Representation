#include <iostream>
#include "Playlist.h"

using namespace std;

int main()
{
    listPlaylist L;
    adrPlaylist p;
    adrMusic q;

    string namaPlaylist, genrePlaylist;
    string namaMusic, genreMusic, author;

    createPlaylist(L);

    p = createElmPlaylist("rock" , "rock");
    addPlaylist(L,p);
    p = createElmPlaylist("pop", "pop");
    addPlaylist(L,p);

    q = createElmMusic("Creep", "rock", "radiohead");
    addMusic(L,p, q, "rock");
    q = createElmMusic("Out of touch", "pop", "hail and oaths");
    addMusic(L,p, q, "pop");



    cout << "\nTampilan List Playlist" << "\n";
    displayPlaylist(L);


    return 0;
}
