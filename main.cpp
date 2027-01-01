#include "MusicManager.h"

using namespace std;

int main()
{
    MusicManager musicManager;
    string command;

    while (cin >> command)
    {
        try
        {
            if (command == "exit")
            {
                break;
            }
            else if (command == "adds_name")
            {
                string name;
                cin >> name;
                musicManager.adds_name(name);
            }
            else if (command == "dels_id")
            {
                int id;
                cin >> id;
                musicManager.dels_id(id);
            }
            else if (command == "find_id")
            {
                int id;
                cin >> id;
                musicManager.find_id(id);
            }
            else if (command == "prints")
            {
                musicManager.prints();
            }
            else if (command == "cls")
            {
                musicManager.cls();
            }
            else if (command == "findm_name")
            {
                string name;
                cin >> name;
                musicManager.findm_name(name);
            }
            else if (command == "delm")
            {
                int artistId, songId;
                cin >> artistId >> songId;
                musicManager.delm(artistId, songId);
            }
            else if (command == "addms")
            {
                musicManager.addms();
            }
            else if (command == "search")
            {
                int param1, param2;
                char str[100];
                cin >> param1 >> param2 >> str;
                cout << musicManager.search(param1, param2, str) << endl;
            }
            else if (command == "countw")
            {
                int param1, param2;
                char str[100];
                cin >> param1 >> param2 >> str;
                cout << musicManager.countw(param1, param2, str) << endl;
            }
            else if (command == "addp")
            {
                string playlistName;
                cin >> playlistName;
                musicManager.addp(playlistName);
            }
            else if (command == "addmp")
            {
                int playlistId, musicId;
                cin >> playlistId >> musicId;
                musicManager.addmp(playlistId, musicId);
            }
            else if (command == "searchp")
            {
                int playlistId;
                cin >> playlistId;
                musicManager.searchp(playlistId);
            }
            else if (command == "searchm")
            {
                int playlistId, songId;
                cin >> playlistId >> songId;
                musicManager.searchm(playlistId, songId);
            }
            else if (command == "delmp")
            {
                int playlistId, musicId;
                cin >> playlistId >> musicId;
                musicManager.delmp(playlistId, musicId);
            }
            else if (command == "showp")
            {
                int playlistId;
                cin >> playlistId;
                musicManager.showp(playlistId);
            }
            else if (command == "addqp")
            {
                int playlistId;
                cin >> playlistId;
                musicManager.addqp(playlistId);
            }
            else if (command == "pop")
            {
                musicManager.pop();
            }
            else
            {
                cout << "Unknown command\n";
            }
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
        }
    }

    return 0;
}
