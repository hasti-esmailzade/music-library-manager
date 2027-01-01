#include "Song.h"

int Song::nextId = 0;

Song::Song(string _name, int _year) : name(_name), year(_year), id(nextId++) {}

Song::Song(): id(-1) {}

Song::~Song() {}

void Song::setLyrics(char _lyrics[256])
{
    int i = 0;
    int j = 0;

    while (_lyrics[i] != '\0') {
        lyrics[j] = _lyrics[i];
        i++;
        j++;
    }

    lyrics[j] = '\0';
}

string Song::getName()
{
    return name;
}

int Song::getId() const
{
    return id;
}

const char * Song::getLyrics()
{
    return lyrics;
}

int Song::getYear()
{
    return year;
}

void Song::display()
{
    cout << id << " " << name << " " << year << " " << lyrics << endl;
}