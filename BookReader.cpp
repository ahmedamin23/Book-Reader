#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
using namespace std;

class User
{
private:
    string User_Name;
    string Password;
    string Name;
    string Email;

public:
    vector<string> My_History_Records; // mapping Book_Code To His Records
    User()
    {
    }
    const string &Get_User_Name() const
    {
        return User_Name;
    }
    const string &Get_PassWord() const
    {
        return Password;
    }
    const string &Get_Name() const
    {
        return Name;
    }
    const string &Get_Email() const
    {
        return Email;
    }
    void Set_User_Name(string &User_Name)
    {
        this->User_Name = User_Name;
    }
    void Set_Password(string &Password)
    {
        this->Password = Password;
    }
    void Set_Name(string &Name)
    {
        this->Name = Name;
    }
    void Set_Email(string &Email)
    {
        this->Email = Email;
    }
    User(const string &User_Name, const string &Password, const string &Name, const string &Email)
    {
        this->User_Name = User_Name;
        this->Password = Password;
        this->Name = Name;
        this->Email = Email;
    }

    void Print_User(const User &s)
    {
        cout << "User_Name:" << s.User_Name << endl;
        cout << "Name:" << s.Name << endl;
        cout << "password:" << s.Password << endl;
        cout << "Email:" << s.Email << endl;
    };
    void Hello_User(const User &s)
    {
        cout << "Hello " << s.User_Name;
        if (User_Name != "mostafa_admin")
            cout << " " << "User_view" << endl;
        else
            cout << " " << "Admin_view" << endl;
    };
    void My_Records(const int &Book_idx, const string &Book_Page_Record)
    {
        My_History_Records.push_back(Book_Page_Record);
    };
};

class Book
{
private:
    int Book_Code;
    string Title;
    string Author_Name;
    int Book_Pages;
    int Current_page; // related to (prev && next Pages)of the Book
    int Book_idx;
    vector<string> bookId_PageContent; // Page content

public:
    const int &Get_Current_page() const
    {
        return Current_page;
    }
    void Set_Current_page(const int &Current_Page)
    {
        this->Current_page = Current_Page;
    }
    const int &Get_Book_idx() const
    {
        return Book_idx;
    }
    void Set_Book_idx(const int &Book_idx)
    {
        this->Book_idx = Book_idx;
    }
    int Control_Menu()
    {
        int choice = 0;
        cout << "1.Next Page \n";
        cout << "2.Prev Page \n";
        cout << "3.Stop Reading \n";
        cout << "enter choice \n";
        cin >> choice;
        switch (choice)
        {
        case 1:
            Next_Page();
            break;
        case 2:
            Prev_Page();
        case 3:
            break;
        default:
            break;
        }
        return choice;
    }
    void Control_Pages(int Current_page = 1)
    {
        this->Current_page = Current_page;
        cout << "Current Page:" << this->Current_page << "/" << Book_Pages << endl;
        cout << bookId_PageContent[this->Current_page - 1] << endl;
        cout << endl;
        while (true)
        {
            int My_choice = Control_Menu();
            if (My_choice == 3)
                return;
            cout << "Current Page:" << this->Current_page << "/" << Book_Pages << endl;
            cout << bookId_PageContent[this->Current_page - 1] << endl;
            cout << endl;
        }
    }
    void Next_Page() // next page of the Book
    {
        if (Current_page < Book_Pages)
            Current_page++;
    }
    void Prev_Page() // prev Page of the Book
    {
        if (Current_page > 1)
            Current_page--;
    }
    vector<string> &Get_bookId_PageContent()
    {
        return bookId_PageContent;
    }
    void Set_bookId_PageContent(const vector<string> &bookId_PageContent)
    {
        this->bookId_PageContent = bookId_PageContent;
    }
    Book() {}
    Book(const int &Book_Code, const string &Title, const string &Author_Name, const int &Book_Pages, const int &Book_idx)
    {
        this->Book_Code = Book_Code;
        this->Title = Title;
        this->Author_Name = Author_Name;
        this->Book_Pages = Book_Pages;
        this->Book_idx = Book_idx;
    }
    const int &get_Book_Code() const
    {
        return Book_Code;
    }
    const string &get_Title() const
    {
        return Title;
    }
    const string &get_Author_Name() const
    {
        return Author_Name;
    }
    const int &get_Book_Pages() const
    {
        return Book_Pages;
    }
    void set_Book_Code(const int &Book_Code)
    {
        this->Book_Code = Book_Code;
    }
    void set_Title(const string &Title)
    {
        this->Title = Title;
    }
    void set_Author_Name(const string &Author_Name)
    {
        this->Author_Name = Author_Name;
    }
    void set_Book_Pages(const int &Book_Pages)
    {
        this->Book_Pages = Book_Pages;
    }
};
class User_Manager
{
private:
    map<string, User> User_Objects; // Put all objects into Map
    User Current_User;              // to easily know what is Current User
public:
    map<string, User> &Get_User_Objects()
    {
        return User_Objects;
    }
    void Set_User_Objects(const map<string, User> &User_Objects)
    {
        this->User_Objects = User_Objects;
    }
    User &Get_Current_User()
    {
        return Current_User;
    }
    void Set_Current_User(const User &Current_User)
    {
        this->Current_User = Current_User;
    }
    User_Manager()
    {
    }
    void Load_init_Users() // Load Database of the Initial Users
    {
        Add_Admin();
    }
    void Add_Admin() // Add admin of the library
    {
        User My_User("mostafa_admin", "111", "Mostafa Saad ibrahim", "Mostafa-saad-ibrahim@gmail.com");
        User_Objects[My_User.Get_User_Name()] = My_User;
        Current_User = My_User;
    }
    User Get_Admin_obj()
    {
        return User_Objects["mostafa_admin"];
    }
    void View_Profile()
    {
        Current_User.Print_User(Current_User);
    };
    void Hello_User()
    {
        Current_User.Hello_User(Current_User);
    };

    void Login()
    {
        while (true)
        {
            string My_User_Name, My_Password;
            cout << "enter User Name:";
            cin.ignore(250, '\n');
            getline(cin, My_User_Name);
            cout << "enter Password:";
            cin >> My_Password;
            ///////////////////////////////////////////////////////
            auto it = User_Objects.find(My_User_Name);
            bool is_Found = (User_Objects[My_User_Name].Get_PassWord() == My_Password);
            if (it != User_Objects.end() && is_Found)
            {
                Current_User = User_Objects[My_User_Name];
                break;
            }
            else
            {
                cout << "incorrect User_Name Or Password \n";
            }
        }
    };
    void SignUp()
    {

        User My_User;
        string My_User_Name, My_Password, Name, Email;
        while (true)
        {
            cout << "enter User Name:";
            cin.ignore(250, '\n');
            getline(cin, My_User_Name);
            cout << "enter Password:";
            cin >> My_Password;
            cout << "enter Name:";
            cin.ignore(250, '\n');
            getline(cin, Name);
            cout << "enter Email:";
            cin >> Email;
            ////////////////////////////////////////////////////////
            auto it = User_Objects.find(My_User_Name);
            bool is_found2 = (User_Objects[My_User_Name].Get_PassWord() == My_Password);
            bool is_found3 = (User_Objects[My_User_Name].Get_Name() == Name);

            if (it == User_Objects.end() && is_found2 && is_found3)
            {
                cout << "these Data Already Found in Our DataBase Please enter Another one\n";
            }
            else
            {
                My_User.Set_User_Name(My_User_Name);
                My_User.Set_Password(My_Password);
                My_User.Set_Name(Name);
                My_User.Set_Email(Email);
                /////////////////////////////////////
                User_Objects[My_User_Name] = My_User;
                Current_User = My_User;
                break;
            }
        }
    };
};
class Book_Manager
{
private:
    map<int, Book> books_obj; // mathch book idx with Book Code
public:
    Book Current_Book;
    static int Book_idx;
    User_Manager obj;
    map<int, Book> &Get_books_obj()
    {
        return books_obj;
    }

    const Book &Get_Current_Book() const
    {
        return Current_Book;
    }
    void Set_Current_Book(const int &My_Book_idx)
    {
        Current_Book = books_obj[My_Book_idx];
    }
    const map<int, Book> &Get_bookId_PageContent() const
    {
        return books_obj;
    }
    void Set_bookId_PageContent(const map<int, Book> &books_obj)
    {
        this->books_obj = books_obj;
    }
    void Load_init_Books() // Load Database of the Initial Books
    {
        Add_initial_Books();
    }
    int List_Available_Books()
    {
        cout << "Our Current Book Collection \n";

        for (auto &pair : books_obj)
        {
            cout << pair.first << " " << pair.second.get_Title() << endl;
        }
        cout << "Choose A Book \n";
        cout << "enter range from 1 - " << Book_idx << endl;
        int choice;
        cin >> choice;
        return choice;
    }
    Book_Manager()
    {
    }
    void Add_initial_Books()
    {
        Book Book1(150, "C++ How to Program", "Ahmed Amin", 4, 1);
        Book1.Get_bookId_PageContent().push_back("C1");
        Book1.Get_bookId_PageContent().push_back("C2");
        Book1.Get_bookId_PageContent().push_back("C3");
        Book1.Get_bookId_PageContent().push_back("C4");
        Book Book2(200, "Design Pattern", "Mohamed Elkassem", 3, 2);
        Book2.Get_bookId_PageContent().push_back("D1");
        Book2.Get_bookId_PageContent().push_back("D2");
        Book2.Get_bookId_PageContent().push_back("D3");
        Book Book3(300, "intro to algo", "Mossad", 5, 3);
        Book3.Get_bookId_PageContent().push_back("sa1");
        Book3.Get_bookId_PageContent().push_back("sa2");
        Book3.Get_bookId_PageContent().push_back("sa3");
        Book3.Get_bookId_PageContent().push_back("sa4");
        Book3.Get_bookId_PageContent().push_back("sa5");
        books_obj[++Book_idx] = Book1;
        books_obj[++Book_idx] = Book2;
        books_obj[++Book_idx] = Book3;
    }
    void Add_Books()
    {
        Book My_Book;
        int Book_code, Book_Pages;
        string Title, Author_Name;
        int My_Idx = ++Book_idx;

        while (true)
        {
            // cout << "enter BookCode && Title && AuthorName && BookPages \n";
            cout << "enter Book Code:";
            cin >> Book_code;
            cout << "enter Book Title:";
            cin.ignore(250, '\n');
            getline(cin, Title);
            cout << "enter auhor name:";
            getline(cin, Author_Name);
            cout << "enter Book Pages:";
            cin >> Book_Pages;

            bool is_found = false; // is book found in the list?
            for (auto &pair : Get_books_obj())
            {
                if (pair.second.get_Title() == Title || pair.second.get_Book_Code() == Book_code)
                {
                    is_found = true;
                    break;
                }
            }
            if (!is_found)
            {
                My_Book.set_Book_Code(Book_code);
                My_Book.set_Title(Title);
                My_Book.set_Author_Name(Author_Name);
                My_Book.set_Book_Pages(Book_Pages);
                My_Book.Set_Book_idx(Book_idx);
                cout << "enter pages Content" << endl;
                int i = 0;
                vector<string> bookId_PageContent;
                while (i < Book_Pages)
                {
                    cout << "enter content Book_Page Number:" << (i + 1) << endl;
                    string content;
                    cin >> content;
                    bookId_PageContent.push_back(content);
                    i++;
                }
                My_Book.Set_bookId_PageContent(bookId_PageContent);
                books_obj[My_Idx] = My_Book;
                break;
            }
            cout << "Invalid Input please Try Again \n";
        }
    }
};
int Book_Manager::Book_idx = 0;
class BookReder
{
private:
    User_Manager um_obj;
    Book_Manager bm_obj;
    int choice;
    int Books_choice;
    void Load_Database()
    {
        um_obj.Load_init_Users();
        bm_obj.Load_init_Books();
    }
    void Make_Record(User &Current_User, const Book &Current_Book)
    {
        time_t timestamp = time(nullptr);
        struct tm Date = *localtime(&timestamp);
        stringstream oss;
        oss << Current_Book.get_Book_Code() << " "
            << Current_Book.Get_Current_page()
            << "/" << Current_Book.get_Book_Pages()
            << "-" << put_time(&Date, "%d/%m-%Y %H-%M-%S");
        string My_Str = oss.str();
        // My_Str = Current_Book.get_Book_Code() + " " + My_Str;
        Current_User.My_Records(Current_Book.Get_Book_idx(), My_Str);
        um_obj.Get_User_Objects()[Current_User.Get_User_Name()] = Current_User;
    }

    void Record_Ready_For_Print(const User &Current_User, int iter = 0)
    {
        string My_Str = Current_User.My_History_Records[iter];
        stringstream My_stream(My_Str);
        int My_Book_Code;
        My_stream >> My_Book_Code;
        int pos = My_Str.find(" ");
        My_Str.erase(0, pos);
        My_Str = " Page:" + My_Str;
        for (int i = 0; i < (int)bm_obj.Get_books_obj().size(); i++)
            if ((bm_obj.Get_books_obj()[i].get_Book_Code() == My_Book_Code))
            {
                My_Str = bm_obj.Get_books_obj()[i].get_Title() + My_Str;
                cout << (iter + 1) << " " << My_Str << endl;
                break;
            }
    }
    int Select_A_Record(User &Current_User, const int &My_Choosed_Record)
    {
        string My_Str = Current_User.My_History_Records[My_Choosed_Record - 1];
        stringstream My_stream(My_Str);
        int My_Book_Code;
        int Current_Page;
        My_stream >> My_Book_Code >> Current_Page;

        for (int i = 0; i < (int)bm_obj.Get_books_obj().size(); i++)
            if ((bm_obj.Get_books_obj()[i].get_Book_Code() == My_Book_Code))
            {
                bm_obj.Current_Book = bm_obj.Get_books_obj()[i];
                break;
            }
        // bm_obj.Current_Book.Control_Pages(Current_Page);
        return Current_Page;
    }
    bool Check_If_Admin()
    {
        bool User_name = um_obj.Get_Current_User().Get_User_Name() ==
                         um_obj.Get_Admin_obj().Get_User_Name();
        bool Password = um_obj.Get_Current_User().Get_PassWord() ==
                        um_obj.Get_Admin_obj().Get_PassWord();
        return (User_name && Password);
    }
    void Main_Menu_Admin()
    {
        while (true)
        {
            cout << "1.view Profile " << endl;
            cout << "2.Add Book " << endl;
            cout << "3.Logout " << endl;
            cout << "enter Number in Range 1-3 \n";
            cin >> choice;
            if (choice == 1)
                um_obj.View_Profile();
            else if (choice == 2)
                bm_obj.Add_Books();
            else if (choice == 3)
            {
                cout << "Admin Logged Out Succesfully \n";
                break;
            }
        }
    }
    void Registration_Page()
    {
        while (true)
        {
            cout << "1.Login " << endl;
            cout << "2.SignUp " << endl;
            cout << "3.Cancel Program " << endl;
            cout << "enter Number in Range 1-3 \n";
            cin >> choice;
            if (choice == 1 || choice == 2 || choice == 3)
            {
                if (choice == 1)
                {
                    um_obj.Login();
                    bool Admin = Check_If_Admin();
                    if (Admin)
                    {
                        choice = 10;
                    }
                    break;
                }
                else if (choice == 2)
                {
                    um_obj.SignUp();
                    break;
                }
                else
                    return;
                break;
            }
            else
                continue;
        }
    };
    void Main_Menu_User()
    {

        cout << "1.view Profile " << endl;
        cout << "2.List && Select From Reading History " << endl;
        cout << "3.List && Select From Available Books " << endl;
        cout << "4.Logout " << endl;
        cout << "enter Number in Range 1-4 \n";
        cin >> choice;
        while (true)
        {
            if (choice == 1)
            {
                um_obj.View_Profile();
                break;
            }
            else if (choice == 2)
                break;
            else if (choice == 3)
            {
                Books_choice = bm_obj.List_Available_Books();
                break;
            }
            else if (choice == 4)
                break;
        }
    }

public:
    BookReder()
    {
        Load_Database();
    }

    void Run()
    {
        while (true)
        {
            Registration_Page();
            if (choice == 3)
                return;
            um_obj.Hello_User();
            if (choice == 10) // we make choice ==10 in registration page if Admin is Logined
            {
                Main_Menu_Admin();
            }
            else
            {
                while (true)
                {
                    Main_Menu_User();
                    if (choice == 4)
                    {
                        cout << "Logged Out Successfully \n";
                        break;
                    }
                    else if (choice == 3)
                    {
                        bm_obj.Set_Current_Book(Books_choice);
                        bm_obj.Current_Book.Control_Pages();
                        Make_Record(um_obj.Get_Current_User(), bm_obj.Current_Book);
                        continue;
                    }
                    else if (choice == 2)
                    {
                        // Make a Case For No Records
                        if (um_obj.Get_Current_User().My_History_Records.size() == 0)
                        {
                            cout << "No Records----The List Is Empty \n";
                            continue;
                        }
                        else
                        {
                            cout << "choose A Record \n"; // if There are Records!!!!!!!!!!
                            for (int i = 0; i < (int)um_obj.Get_Current_User().My_History_Records.size();
                                 i++)
                            {
                                Record_Ready_For_Print(um_obj.Get_Current_User(), i);
                            }
                            int My_Choosed_Record = 0;
                            cin >> My_Choosed_Record;
                            while (um_obj.Get_Current_User().My_History_Records.size() < My_Choosed_Record)
                            {
                                cout << "Invalid Record Please enter Valid one " << endl;
                                cin >> My_Choosed_Record;
                            }
                            int Current_Page = Select_A_Record(um_obj.Get_Current_User(), My_Choosed_Record);
                            bm_obj.Current_Book.Control_Pages(Current_Page);
                            Make_Record(um_obj.Get_Current_User(), bm_obj.Current_Book);
                            continue;
                        }
                    }
                }
            }
        }
    }
};
int main()
{
    BookReder b1;
    b1.Run();
}