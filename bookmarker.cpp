#include <iostream> // printing
#include <string>   // string manipulation
#include <fstream>  // r/w txt operations
#include <conio.h>  // key inputs

using namespace std;

string title_color = "\033[30;48;2;40;220;180m";
string home_list[] = {"Library", "Add new books", "Delete read book", "Update bookmark"};

// file writer----------------------------------

void write_meta(string title, int pgn)
{
    ofstream fl_out("markMeta.txt", ios::app);
    fl_out << title << "|" << pgn << endl;
    fl_out.close();
}

// Scroller list with key interactions----------
int scroller(string lst[], int n)
{
    
    
    int special_idx = 0;
    string special_item;
    bool loop = true;

    while (loop)
    {
        
        special_idx = (special_idx + n) % n;
        string tmp = title_color;
        tmp.append(lst[special_idx]);
        special_item = tmp;
        special_item.append("\033[0m");

        cout << "\033[2J\033[H"; // clears the whole terminal before printing again (or first time)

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

        if(key_pressed == 224){
            switch(_getch()){
                case 72:
                    special_idx -= 1;
                break;

                case 80:
                    special_idx += 1;
                break;
            }  
        }else if(key_pressed == 27 || key_pressed == 3){
            cout<< "escaped"<<endl;
            loop = false;
        }else if(key_pressed == 13){
            return special_idx;
        }
        
    }
}





//-------------------MAIN-----------------------
int main()
{
    // string keys_entered;

    // cout << "\033[30;48;2;40;220;180mBooks: \033[0m" << endl;
    cout << "--------------" << endl;

    // getline(cin,keys_entered);

    // cout<<"You entered: "<<keys_entered<<"\n"<<"Please enter any key to exit...";
    int nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]));
    cout << "Next page will go with option: " << nxt << endl; 

    return 0;
}