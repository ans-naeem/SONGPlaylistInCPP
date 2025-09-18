#include "Playlist.h"
#include <iostream>
#include <stdexcept>

Playlist::Playlist() : head(nullptr) {}

Playlist::~Playlist() {
    SongNode* cur = head;
    while (cur) {
        SongNode* temp = cur;
        cur = cur->next;
        delete temp;
    }
}

// Functionality #1: Add New Song
void Playlist::addSong() {
    std::string title, artist, durStr;
    int duration = 0;
    std::cout << "Adding a new song to the playlist.\n";
    while (true) {
        // Prompt user
        std::cout << "Enter title: ";
        std::getline(std::cin >> std::ws, title);

        std::cout << "Enter artist: ";
        std::getline(std::cin >> std::ws, artist);

        std::cout << "Enter duration (in seconds): ";
        std::getline(std::cin, durStr);

        try {
            size_t idx = 0;
            int d = std::stoi(durStr, &idx);

            if (idx != durStr.size() || d <= 0) {
                throw std::invalid_argument("invalid duration");
            }

            duration = d;
            break; // success
        } catch (...) {
            std::cout << "Invalid duration. Duration must be a positive integer. Please re-enter the song.\n";
        }
    }

    // Create node and append
    SongNode* node = new SongNode(title, artist, duration);
    if (!head) {
        head = node;
    } else {
        SongNode* cur = head;
        while (cur->next) cur = cur->next;
        cur->next = node;
    }

    std::cout << "Song added: \"" << title << "\" by " << artist
              << " (" << duration << "s)\n";
}

// Functionality #2: Delete Song by Title
void Playlist::deleteSong() {
    if (!head) {
        std::cout << "Playlist is empty. Nothing to delete.\n";
        return;
    }

    std::string title;
    std::cout << "Enter title to delete: ";
    std::getline(std::cin >> std::ws, title);

    bool deleted = false;

    // Delete any matching nodes at the head
    while (head && head->title == title) {
        SongNode* temp = head;
        head = head->next;
        delete temp;
        deleted = true;
    }

    // Now delete matches after the head
    SongNode* cur = head;
    while (cur && cur->next) {
        if (cur->next->title == title) {
            SongNode* temp = cur->next;
            cur->next = cur->next->next;
            delete temp;
            deleted = true;
        } else {
            cur = cur->next;
        }
    }

    if (deleted) {
        std::cout << "Deleted all songs titled '" << title << "'.\n";
    } else {
        std::cout << "No song titled '" << title << "' found.\n";
    }
}

// Functionality #3: Play Next Song
void Playlist::playNext() {
    if (!head) {
        std::cout << "Playlist is empty.\n";
        return;
    }

    // Store head (the song to play)
    SongNode* playing = head;
    head = head->next; // move head forward

    if (!head) {
        // Only one song in playlist
        std::cout << "Now playing: " << playing->title 
                  << " by " << playing->artist 
                  << ". Remaining: 0 songs.\n";
        head = playing;  // keep the only song as head
        return;
    }

    // Move "playing" to the end
    SongNode* cur = head;
    int count = 1; // start counting from the new head
    while (cur->next) {
        cur = cur->next;
        count++;
    }
    cur->next = playing;
    playing->next = nullptr;

    std::cout << "Now playing: " << playing->title 
              << " by " << playing->artist 
              << ". Remaining: " << count << " songs.\n";
}


