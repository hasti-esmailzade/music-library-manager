#pragma once 
#include "Song.h"
#include "LinkedList.h"

class Singer
{
private:
    static int nextId;
    int id;
    string name;
    LinkedList<Song> songs;

public:
    Singer(string);
    Singer();
    ~Singer();
    int getId() const;
    string getName() const;
    LinkedList<Song>& getSongs();
    void display();
};