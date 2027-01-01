#pragma once
#include "iostream"
using namespace std;

class Song
{
private:
    static int nextId;
    int id;
    string name;
    int year;
    char lyrics[256];

public:
    Song(string,int);
    Song();
    ~Song();
    void setLyrics(char[256]);
    string getName();
    int getId() const;
    const char* getLyrics();
    int getYear();
    void display();
};
