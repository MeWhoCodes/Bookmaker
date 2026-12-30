#include <iostream> // printing
#include <string>   // string manipulation
#include <fstream>  // r/w txt operations
#include <conio.h>  // key inputs
#include <windows.h> // system for running shell commands
#include <ctype.h>  // checking keys

using namespace std;

string title_color = "\033[30;48;2;40;220;180m";
string home_list[] = {"Library", "Add new books", "Delete book", "Update bookmark", "Exit"};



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
            return -1;
        }
        else if (key_pressed == 13)
        {
            return special_idx;
        }
    }
}


// Search Scroller list with key interactions---

int search_scroller(string lst[], int n, string title = "", string mssg = "")


{
    if (n == 0) return -1; // no books at all

    int discarded[n];
    int special_idx = 0;
    string search = "";

    cout << "\033[2J\033[H";

    for (int i = 0; i < n; i++) {
        discarded[i] = 0; // nothing is hidden at the start
    }

    while (true)
    {
        cout << "\033[H\033[J"; // go to top and clear old text
        cout << title << endl;
        cout << mssg << search << endl;

        int number = 0; // numbering for the visible books only
        for (int i = 0; i < n; i++)
        {
            if (discarded[i]) continue; // skip books that don't match

            if (i == special_idx)
                cout << number << ". " << title_color << lst[i] << "\033[0m" << endl;
            else
                cout << number << ". " << lst[i] << endl;

            number++;
        }

        if (number == 0) cout << "No books found" << endl;

        int key_pressed = _getch();

        if (key_pressed == 224 || key_pressed == 0)
        {
            int arrow = _getch();
            int step = (arrow == 72) ? -1 : (arrow == 80) ? 1 : 0;

            if (step != 0 && !discarded[special_idx]) {
                do {
                    special_idx = (special_idx + step + n) % n;
                } while (discarded[special_idx]);
            }
        }
        else if (key_pressed == 27 || key_pressed == 3) {
            return -1;
        }
        else if (key_pressed == 13) {
            if (!discarded[special_idx]) return special_idx;
        }
        else if (isprint(key_pressed) || key_pressed == 8) {
            if (key_pressed != 8) search += char(key_pressed);
            else if (!search.empty()) search.pop_back();

            // recheck every book, so backspace can bring them back
            for (int i = n - 1; i >= 0; i--) {
                string name = lst[i].substr(0, lst[i].rfind(' ')); // leave out page number
                discarded[i] = (name.find(search) == string::npos);
                if (!discarded[i]) special_idx = i; // ends on the first match
            }
        }
    }
}


// file writer----------------------------------

void write_meta(string title, int pgn)
{
    fstream fl_out("viewer/markMeta.txt", ios::app);
    fl_out << title << " " << pgn << endl;
    fl_out.close();
}


//  library--------------------------------------
void libOpener(){ // the manual method


    int capacity = 1;
    string* books_shelf = new string[1];
    string line;
    int n = 0;

    fstream fl("viewer\\markMeta.txt", ios::in);

    fl.seekg(0);

    while(getline(fl,line)){
        if(capacity == n){
            capacity *=2;

            string *bigger = new string[capacity];

            for(int i=0; i<n; i++){
                bigger[i] = books_shelf[i];
            }

            delete[] books_shelf;
            books_shelf = bigger;     
        }

        books_shelf[n] = line;
        n+=1;
    }
 
    int book_idx = search_scroller(books_shelf,n,"\033[38;2;220;190;255;48;2;20;10;40mBook marker -> Library\033[K\033[0m","Search for: ");
    if (book_idx < 0) {
        delete[] books_shelf;
        fl.close();
        return;
    }

    string selected_book = books_shelf[book_idx];

    string book_name = selected_book.substr(0,selected_book.rfind(' '));
    string pgn = selected_book.substr(selected_book.rfind(' ')+1);

    string args = "-page " + pgn + " \"books\\" + book_name + "\"";

    ShellExecuteA(NULL, "open", "viewer\\SumatraPDF-3.6.1-64.exe", args.c_str(), NULL, SW_SHOWNORMAL);

    delete[] books_shelf;
    fl.close();

}



// EXIT-----------------------------------------
int exit(){
    cout << "\033[J\033[H";
    // cout << "Are you sure you want to exit the program?" << endl;
    string yn[] = {"No","Yes"};

    int nxt = scroller(yn,2, "\033[38;2;220;190;255;48;2;20;10;40mExiting...\033[K\033[0m" , "Are you sure you want to exit?");
    return nxt;
    
}

void add_all(){
    
}



//-------------------MAIN-----------------------
int main()
{
    bool exiting = false;
    //                                                                                 |      Text     | background        | clear EOL and reset
    int nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBook marker\033[K\033[0m", "Select from following operations:");

    while(!exiting){
        switch(nxt){

            case -1:
                nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBookmarker\033[K\033[0m", "Select from following operations:");
            break;


            case 0:{ // library, opens books from their last pg no.
                    libOpener();
                    nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBookmarker\033[K\033[0m", "Select from following operations:");
            
                
            }
            break;


            
            case 1: // Add new books
                {
                    string adding_options[2] = {"Add all new books","Add a single book"};
                    nxt = scroller(adding_options,2,"\033[38;2;220;190;255;48;2;20;10;40mBookmarker -> Adding new books\033[K\033[0m","How would you like to add new books?");
                    if(nxt < 0){
                        break;
                    }else if(nxt == 1){
                        // automatically add all new books
                        add_all();
                    }else if(nxt == 2){
                        // manual selection of the book the user wants to add
                    }
                    nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBookmarker\033[K\033[0m", "Select from following operations:");
                }
            break;

            

            case 2: // Delete books
                nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBookmarker\033[K\033[0m", "Select from following operations:");
            break;

            case 3: // Update bookmarks
                nxt = scroller(home_list, sizeof(home_list) / sizeof(home_list[0]), "\033[38;2;220;190;255;48;2;20;10;40mBookmarker\033[K\033[0m", "Select from following operations:");
            break;

            case 4: // exit confirmation
                int is_exit = exit();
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