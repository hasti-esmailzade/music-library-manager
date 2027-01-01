#pragma once
#include "Singer.h"
#include "PlayList.h"
#include "SuffixArray.h"
#include "Vector.h"
#include "Queue.h"

class MusicManager
{
private:
    SparseSet<Singer> singers;
    Vector<PlayList> playLists;
    Queue<PlayList> play;

public:
    MusicManager();
    ~MusicManager();
    void adds_name(string);
    void dels_id(int);
    void find_id(int);
    void prints();
    void cls();
    void findm_name(string);
    void delm(int artistId, int songId);
    void addms();
    int search(int, int, char[]);
    int countw(int, int, char[]);
    void addp(string);
    void addmp(int, int);
    void searchp(int);
    void searchm(int, int);
    void delmp(int, int);
    int partition(Song *,int,int);
    void quickSort(Song *,int,int);
    void showp(int);
    void addqp(int);
    void pop();
};