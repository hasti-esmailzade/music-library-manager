#pragma once
#include "Song.h"
#include "SparseSet.h"

class PlayList
{
private:
    static int nextId;
    int id;
    string name;
    SparseSet<Song> songs;

public:
    PlayList(string);
    PlayList();
    PlayList(const PlayList &other);
    PlayList &operator=(const PlayList &other);
    int getId() const;
    SparseSet<Song>& getSongs();
    string getName() const;
};
