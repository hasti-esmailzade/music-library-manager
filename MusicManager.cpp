#include "MusicManager.h"

MusicManager::MusicManager() : singers(100) {}

MusicManager::~MusicManager() {}

void MusicManager::adds_name(string name)
{
    Singer singer(name);
    singers.insert(singer);
}

void MusicManager::dels_id(int id)
{
    singers.remove(id);
}

void MusicManager::find_id(int id)
{
    if (singers.contains(id))
    {
        Singer singer = singers.get(id);
        singer.display();
    }
}

void MusicManager::prints()
{
    singers.Display();
}

void MusicManager::cls()
{
    singers.clear();
    playLists.clear();
}

void MusicManager::findm_name(string _name)
{
    bool flag = true;
    Singer *Singers = singers.getDenseArray();
    int size = singers.getSize();

    for (int i = 0; i < size; i++)
    {
        LinkedList<Song> songs = Singers[i].getSongs();
        Node<Song> *current = songs.getHead();
        while (current)
        {
            if (current->data.getName() == _name)
            {
                current->data.display();
                flag = false;
            }
            current = current->next;
        }
    }

    if (flag)
    {
        cout << "There is no music with this name.\n";
    }
}

void MusicManager::delm(int artistId, int songId)
{
    Singer& singer = singers.get(artistId);
    LinkedList<Song>& songs = singer.getSongs();
    songs.remove(songId);
    for (int i = 0; i < playLists.getSize(); i++)
    {
        SparseSet<Song>& pSongs = playLists[i].getSongs();
        pSongs.remove(songId);
    }
}

void MusicManager::addms()
{
    string musicName, singerName;
    int year, singerID;
    cin >> musicName >> year;
    Song song(musicName, year);
    cin.ignore();
    char line[256], lyrics[256];
    int lyricsIndex = 0, singerId;
    lyrics[0] = '\0';
    while (true)
    {
        cin.getline(line, 256);
        if (line[0] == '"')
        {
            int i = 1;
            while (line[i] != '"' && line[i] != '\0')
            {
                lyrics[lyricsIndex] = line[i];
                lyricsIndex++;
                i++;
            }
            lyrics[lyricsIndex] = '\n';
            lyricsIndex++;
        }
        else
        {
            singerID = 0;
            int i = 0;
            while (line[i] != '\0')
            {
                singerID = singerID * 10 + (line[i] - '0'); // Convert char to int
                i++;
            }
            break;
        }
    }
    lyrics[lyricsIndex] = '\0';
    song.setLyrics(lyrics);

    Singer& singer = singers.get(singerID);
    LinkedList<Song>& songs = singer.getSongs();
    songs.addBack(song);
}

int MusicManager::search(int artistId, int musicId, char pattern[MAX_LEN])
{
    Singer& singer = singers.get(artistId);
    LinkedList<Song>& songs = singer.getSongs();
    Song song = songs.search(musicId);
    const char *lyrics = song.getLyrics();
    int n = 0;
    while (lyrics[n] != '\0')
        n++;

    int suffixArray[MAX_LEN];
    buildSuffixArray(lyrics, n, suffixArray);
    return searchPattern(lyrics, pattern, suffixArray, n);
}

int MusicManager::countw(int artistId, int musicId, char pattern[MAX_LEN])
{
    Singer& singer = singers.get(artistId);
    LinkedList<Song>& songs = singer.getSongs();
    Song song = songs.search(musicId);
    const char *lyrics = song.getLyrics();
    int n = 0;
    while (lyrics[n] != '\0')
        n++;

    int suffixArray[MAX_LEN];
    buildSuffixArray(lyrics, n, suffixArray);
    return countWord(lyrics, pattern, suffixArray, n);
}

void MusicManager::addp(string name)
{
    PlayList playList(name);
    playLists.sortedInsert(playList);
}

void MusicManager::addmp(int musicId, int playListID)
{
    bool flag = true;
    Singer *Singers = singers.getDenseArray();
    int size = singers.getSize();
    char *lyrics;

    int index = playLists.binarySearch(playListID);
    if (index == -1)
    {
        cout << "Playlist with this id doesn't exist!/n";
        return;
    }
    SparseSet<Song>& psongs = playLists[index].getSongs();

    for (int i = 0; i < size && flag; i++)
    {
        LinkedList<Song>& songs = Singers[i].getSongs();
        Node<Song> *current = songs.getHead();
        while (current)
        {
            if (current->data.getId() == musicId)
            {
                psongs.insert(current->data);
                flag = false;
                break;
            }
            current = current->next;
        }
    }

    if (flag)
    {
        cout << "There is no music with this name.\n";
    }
}

void MusicManager::searchp(int id)
{
    int index = playLists.binarySearch(id);
    cout << "playlist name : " << playLists[index].getName() << "\tplaylist id : " << playLists[index].getId() << endl;
}

void MusicManager::searchm(int playListId, int musicId)
{
    int index = playLists.binarySearch(playListId);
    SparseSet<Song>& songs = playLists[index].getSongs();
    if (songs.contains(musicId))
    {
        Song song = songs.get(musicId);
        song.display();
        return;
    }
    cout << "There is no music with this id.\n";
}

void MusicManager::delmp(int playListId, int musicId)
{
    int index = playLists.binarySearch(playListId);
    SparseSet<Song>& songs = playLists[index].getSongs();
    if (songs.contains(musicId))
    {
        songs.remove(musicId);
        return;
    }
    cout << "There is no music with this id.\n";
}

int MusicManager::partition(Song *arr, int low, int high)
{
    Song pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j].getYear() < pivot.getYear())
        {
            i++;
            Song temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    Song temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void MusicManager::quickSort(Song *arr, int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void MusicManager::showp(int id)
{
    int index = playLists.binarySearch(id);
    SparseSet<Song>& songs = playLists[index].getSongs();
    Song *denseArray = songs.getDenseArray();
    int size = songs.getSize();

    quickSort(denseArray, 0, size - 1);

    cout << "Playlist: " << playLists[index].getName() << endl;
    songs.Display();
    return;
}

void MusicManager::addqp(int id)
{
    int index = playLists.binarySearch(id);
    play.push(playLists[index]);
}

void MusicManager::pop()
{
    play.pop();
}