#include<iostream>
#include<string>
using namespace std;

class Libraryitem
{
public:
    virtual void display() = 0;
};

class Book :public Libraryitem
{
    string name;
    string author;
    int pno;
public:
    Book(string n, string a, int bno)
    {
        name = n;
        author = a;
        pno = bno;
    }
    void display()override
    {
        cout << "Book name is " << name << endl;
        cout << "Author name is " << author << endl;
        cout << "Total pages are " << pno << endl;
    }
    string getname()
    {
        return name;
    }
    string getauthor() {
        return author;
    }
    int getpages()
    {
        return pno;
    }
};
class Newspaper : public Libraryitem
{
    string name;
    string edition;
    string date;
public:
    Newspaper()
    {

    }
    Newspaper(string n, string d, string e)
    {
        name = n;
        date = d;
        edition = e;
    }
    void display()override
    {
        cout << "Newspaper name is " << name << endl;
        cout << "Date is " << date << endl;
        cout << "Edition is " << edition << endl;
    }
    string getname()
    {
        return name;
    }
    string getedition()
    {
        return edition;
    }
};
class Library
{
    Book** book;
    Newspaper** news;
    int bsize;
    int nsize;
public:
    Library() {
        bsize = 0;
        nsize = 0;
    }
    void addBook(const Book& b)
    {
        Book** temp = new Book * [bsize + 1];
        for (int i = 0; i < bsize; i++)
        {
            temp[i] = book[i];
        }
        temp[bsize] = new Book(b);
        delete[]book;
        book = temp;
        bsize++;
    }
    void addNewspaper(const Newspaper& n)
    {
        Newspaper** temp = new Newspaper * [nsize + 1];
        for (int i = 0; i < nsize; i++)
        {
            temp[i] = news[i];
        }
        temp[nsize] = new Newspaper(n);
        delete[]news;
        news = temp;
        nsize++;

    }
    void displayCollection()
    {
        cout << "Books details are " << endl;
        for (int i = 0; i < bsize; i++)
        {
            cout << "Book " << i + 1 << " is " << endl;
            book[i]->display();
        }
        cout << "Newpaper details are " << endl;
        for (int i = 0; i < nsize; i++)
        {
            cout << "newspaper " << i + 1 << " is " << endl;
            news[i]->display();
        }
    }
    void sortBooksByPages()
    {
        for (int i = 0; i < bsize; i++)
        {
            for (int j = 0; j < bsize - 1 - i; j++)
            {
                if (book[j]->getpages() > book[j + 1]->getpages())
                {
                    Book* temp = book[j];
                    book[j] = book[j + 1];
                    book[j + 1] = temp;
                }
            }
        }
    }
    void sortNewspapersByEdition()
    {
        for (int i = 0; i < nsize; i++)
        {
            for (int j = 0; j < nsize - 1 - i; j++)
            {
                if (news[j]->getedition() > news[j + 1]->getedition())
                {
                    Newspaper* temp = news[j];
                    news[j] = news[j + 1];
                    news[j + 1] = temp;
                }
            }
        }
    }
    Book* searchBookByTitle(string t)
    {
        for (int i = 0; i < bsize; i++)
        {
            if (t == book[i]->getname())
            {
                return book[i];
            }
        }
        return nullptr;
    }
    Newspaper* searchNewspaperByName(string n)
    {
        for (int i = 0; i < nsize; i++)
        {
            if (n == news[i]->getname())
            {
                return news[i];
            }
        }
        return nullptr;
    }
};
int main() {
  
    Book book1("The Catcher in the Rye", "J.D. Salinger", 277);
    Book book2("To Kill a Mockingbird", "Harper Lee", 324);


    Newspaper newspaper1("Washington Post", "2024-10-13", "Morning Edition");
    Newspaper newspaper2("The Times", "2024-10-12", "Weekend Edition");


    Library library;


    library.addBook(book1);
    library.addBook(book2);
    library.addNewspaper(newspaper1);
    library.addNewspaper(newspaper2);


    cout << "Before Sorting:\n";
    library.displayCollection();

    library.sortBooksByPages();
    library.sortNewspapersByEdition();

    cout << "\nAfter Sorting:\n";
    library.displayCollection();

  
    Book* foundBook = library.searchBookByTitle("The Catcher in the Rye");
    if (foundBook) {
        cout << "\nFound Book:\n";
        foundBook->display();
    }
    else {
        cout << "\nBook not found.\n";
    }

    Newspaper* foundNewspaper = library.searchNewspaperByName("The Times");
    if (foundNewspaper) {
        cout << "\nFound Newspaper:\n";
        foundNewspaper->display();
    }
    else {
        cout << "\nNewspaper not found.\n";
    }

    system("pause");
    return 0;
}
