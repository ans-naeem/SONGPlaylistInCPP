#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <string>

// Node for singly linked list
struct SongNode {
    std::string title;
    std::string artist;
    int duration;     // seconds, must be > 0
    SongNode* next;

    SongNode(const std::string& t, const std::string& a, int d)
        : title(t), artist(a), duration(d), next(nullptr) {}
};

// Playlist class manages the linked list
class Playlist {
    SongNode* head;

public:
    Playlist();
    ~Playlist();

    void addSong();  // functionality #1
    void deleteSong();  // functionality #2
    void playNext(); // functionality #3


    // later you’ll add delete, play, display, shuffle, reverse, exit
};

#endif // PLAYLIST_H
