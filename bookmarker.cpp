#include <iostream> // printing
#include <string>   // string manipulation
#include <fstream>  // r/w txt operations
#include <conio.h>  // key inputs

using namespace std;

string title_color = "\033[30;48;2;40;220;180m";
string home_list[] = {"Library", "Add new books", "Delete book", "Update bookmark", "Exit"};





// file writer----------------------------------

void write_meta(string title, int pgn)
{
    ofstream fl_out("markMeta.txt", ios::app);
    fl_out << title << "|" << pgn << endl;
    fl_out.close();
}





// Scroller list with key interactions----------

int scroller(string lst[], int n, string title = "", string mssg = "")
{

    int special_idx = 0;
    string special_item;
    bool loop = true;

    cout << "\033[2J\033[H"; // clears the whole terminal before printing again (or first time)

    while (loop)
    {

        special_idx = (special_idx + n) % n;
        string tmp = title_color;
        tmp.append(lst[special_idx]);
        special_item = tmp;
        special_item.append("\033[0m");

        cout << "\033[H";
        cout << title << endl;
        cout << mssg << endl;

        for (int i = 0; i < n; i++)
        {
            if (i == special_idx)
            {
                cout << special_idx << ". " << special_item << endl;
            }
            else
            {
                cout << i << ". " << lst[i] << endl;
            }
        }

        int key_pressed = _getch();

        if (key_pressed == 224 || key_pressed == 0)
        {
            switch (_getch())
            {
            case 72:
                special_idx -= 1;
                break;

            case 80:
                special_idx += 1;
                break;
            }
        }
        else if (key_pressed == 27 || key_pressed == 3)
        {
            cout << "select Exit to exit the program"<<endl;
        }
        else if (key_pressed == 13)
        {
            return special_idx;
        }
    }
}




// EXIT-----------------------------------------
int exit(){
    cout << "\033[J\033[H";
    // cout << "Are you sure you want to exit the program?" << endl;
    string yn[] = {"No","Yes"};

    int nxt = scroller(yn,2, "Exiting..." , "Are you sure you want to exit?");
    return nxt;
    
}





//-------------------MAIN-----------------------
int main()
{
    bool exiting = false;
    //                                                                                 |      Text     | background        | clear EOL and reset
    int nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBookmarker\033[K\033[0m", "Select from following operations:");

    while(!exiting){
        switch(nxt){

            case 1: // library, opens books from their last pg no.
            break;

            case 2: // 
            break;

            case 3: //
            break;

            case 4: // exit confirmation
                bool is_exit = exit();
                if(is_exit == 1){
                    exiting = true;
                    break;
                }else{
                    nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBookmarker\033[K\033[0m", "Select from following operations:");
                }
            break;

        }
    

    }

    return 0;
}