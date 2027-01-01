#include "PlayList.h"

int PlayList::nextId = 0;

PlayList::PlayList(string _name) : name(_name), id(nextId++), songs(1000) {}

PlayList::PlayList() : id(-1), songs(0) {}

PlayList::PlayList(const PlayList &other): id(other.id), name(other.name), songs(other.songs) {}

PlayList & PlayList::operator=(const PlayList &other)
{
    if (this != &other)
    {
        id = other.id;
        name = other.name;
        songs = other.songs; 
    }
    return *this;
}

int PlayList::getId() const
{
    return id;
}

string PlayList::getName() const
{
    return name;
}

SparseSet<Song> &PlayList::getSongs()
{
    return songs;
}