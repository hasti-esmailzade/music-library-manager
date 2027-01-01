#include "Singer.h"

int Singer::nextId = 0;

Singer::Singer(string _name) : name(_name), id(nextId++) {}

Singer::Singer() : id(-1) {}

Singer::~Singer()
{
    songs.clear();
}

int Singer::getId() const
{
    return id;
}

string Singer::getName() const
{
    return name;
}

LinkedList<Song>& Singer::getSongs()
{
    return songs;
}

void Singer::display()
{
    cout << name << " " << id << " songs:\n";
    songs.Display();
}
